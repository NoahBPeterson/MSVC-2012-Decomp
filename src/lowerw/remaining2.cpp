// Lowering for managed code (lowerw.obj): operands into temporaries, pops, calls, rotates, liveness.
// build: /Zc:wchar_t-
#include "managed.h"
#include "context.h"

// The small functions of the symbol that were members of the old tagSYMBOL.
static unsigned SymAttribute(const tagSYMBOL *sym, int bit)
{
    unsigned value = sym->attributes >> bit & 1;
    __assume(value <= 1);
    return value;
}

static unsigned char SymStorageClass(const tagSYMBOL *sym)
{
    unsigned value = sym->flags & 0xc;
    __assume(value <= 0xc);
    return value;
}

static unsigned char SymIsManaged(const tagSYMBOL *sym)
{
    unsigned char value = sym->field_8c_4;
    __assume(value <= 1);
    return value;
}

// @ 0x101f3270 forced frame align on; conv ?CiGetFormalDescrSym@@YIPAUtagSYMBOL@@PAU1@H@Z dead=1
tagSYMBOL *WvmLoGetFuncDescrSym(tagSYMBOL *sym, unsigned char flag)
{
    if (flag && !(sym->flags & 0x200000) && !SymAttribute(sym, 17))
        return sym;
    tagSYMBOL *descr = CiGetFormalDescrSym(sym, flag);
    if (SymAttribute(sym, 16)) {
        unsigned long key = sym->key_5c;
        descr->field_45 = key;
        WvmLoGetFuncDescrSym(symlook(key, descr->module), 0);
    }
    if (SymAttribute(sym, 15) && SymStorageClass(sym) != 0xc && SymAttribute(descr, 17) && SymIsManaged(descr)) {
        if (!descr->nativeEntry) {
            if (!flag)
                return descr;
            WvmMdMakeUnmanagedThunkNativeEntry(descr);
        }
        descr = descr->nativeEntry;
    }
    return descr;
}

// Loads src into a temporary before t.
static __forceinline Tuple *LoadLeaf(Tuple *t, Tuple *src, Tuple *tmp)
{
    unsigned base = src->type.BaseType();
    if (base != 6 && base != 7)
        return Tuple::MakeUnary(0x510, src->type, tmp, src, Tuple::InsertBefore, t);
    return Tuple::MakeMbUnary(0x525, src->type, tmp, src, Tuple::MakeIntConst(g_103fa10c, SizeOf(src->type)),
                              Tuple::InsertBefore, t);
}

// @ 0x101f3c10 forced frame align on
void WvmLowerSymToTmp(Tuple *t, tagSYM *sym)
{
    Tuple *leaf = Tuple::FindSrcSym(t, sym);
    Tuple *tmp = Tuple::MakeTmpVar(leaf->type);
    Tuple *load = LoadLeaf(t, leaf, tmp);
    if (load->src->operandFlags & 0x100)
        Tuple::Volatilize(load, 0);
    Tuple::ReplaceSrc(t, leaf, tmp);
}

// @ 0x101f3320 forced frame align pad
void WvmLoOvCheck(tagFUNC *func, Tuple *t)
{
    Tuple *src = t->src;
    if ((src->type.bits & 0x1f000) == 0x5000) {
        WvmLoOperand(func, src);
        WvmMakeInstr(0x64e, src->type);
    } else if (LeafKindMask(src) && Read_definition(src->sym)) {
        Tuple *def = Read_definition(src->sym);
        switch (def->opcode) {
        case 0x52c:
        case 0x52d:
        case 0x52e:
            WvmLoBinary(func, def, 1);
            break;
        default:
            WvmLoExpr(func, def);
            break;
        }
    } else {
        if (src->kind == 7 && (src->field_1e & 1)) {
            WvmLoIntConst(Tuple::MakeIntConst(g_103fa10c, 0x100));
            WvmMakeInstr(0x653, g_103fa130);
            WvmMakeInstr(0x671, g_103fa130);
        }
        WvmLoOperand(func, src);
    }
}

// @ 0x101f3a30 forced frame align on
void WvmLowerSrcIndir(Tuple *t, Tuple *src, int useVar)
{
    Tuple *load;
    if (useVar)
        load = LoadLeaf(t, src, Tuple::MakeTmpVar(src->type));
    else
        load = Tuple::MakeTmpUnary(0x510, src->type, src, Tuple::InsertBefore, t);
    if (load->src->operandFlags & 0x100)
        Tuple::Volatilize(load, 0);
    Tuple::ReplaceSrc(t, src, load->dst);
}

// @ 0x101f2930 forced conv ?MakeCodeAddr@Tuple@@SIPAV1@KPAUtagSYMBOL@@@Z align; frame align pad
Tuple *WvmChangeToSystemMath(Tuple *t, const unsigned short *name, int count, int isDouble, int size, char *what)
{
    tagCORSIG *sig = (tagCORSIG *)getmem(0, 5);
    tagSYM *arg;
    if (isDouble) {
        arg = SymMakeTmpReg(g_103fa124);
        sig->data[0] = ELEMENT_TYPE_R8;
    } else if (size == 4) {
        arg = SymMakeTmpReg(g_103fa10c);
        sig->data[0] = ELEMENT_TYPE_I4;
    } else {
        arg = SymMakeTmpReg(g_103fa128);
        sig->data[0] = ELEMENT_TYPE_I8;
    }
    sig->length = 1;
    tagSYMBOL *method;
    if (count == 1) {
        method = GetCorMethodSym(L"System.Math", name, 3, what, sig, 1, arg);
    } else {
        method = GetCorMethodSym(L"System.Math", name, 3, what, sig, 2, arg, arg);
        if (Intrin_attrs[t->intrinNum].flags & 0x20) {
            // The arguments of the call stand in the reverse order.
            Tuple *next;
            Tuple *src = t->src->next;
            t->src->next = 0;
            for (; src; src = next) {
                next = src->next;
                Tuple::InsertSrc1(t, src);
            }
        }
    }
    Tuple *call = Tuple::ChangeToCall(t, 0x545, Tuple::MakeCodeAddr(0x505, method), 0xc);
    SymFree(arg);
    return call;
}

// @ 0x101f27f0 forced conv ?MakeCodeAddr@Tuple@@SIPAV1@KPAUtagSYMBOL@@@Z align; frame align pad
Tuple *WvmChangeToInterlocked(Tuple *t, const unsigned short *name, int count, CorElementType)
{
    tagCORSIG *result = (tagCORSIG *)getmem(0, 5);
    result->data[0] = ELEMENT_TYPE_I4;
    result->length = 1;
    tagCORSIG *byRef = (tagCORSIG *)getmem(0, 5);
    byRef->data[0] = ELEMENT_TYPE_BYREF;
    byRef->data[1] = ELEMENT_TYPE_I4;
    byRef->length = 2;

    tagSYM *address = SymMakeTmpReg(g_103fa120);
    tagSYMBOL *symbol = newsym(SSR_ONE, FunctionPool);
    symbol->module = tlsContext.module;
    symbol->flags = 0x2000000;
    symbol->signature = byRef;
    address->symbol = symbol;
    SSSetBESym(symbol, address);

    tagSYM *value;
    if (count > 1)
        value = SymMakeTmpReg(g_103fa10c);
    tagSYMBOL *method;
    switch (count) {
    case 1:
        method = GetCorMethodSym(L"System.Threading.Interlocked", name, 3, 0, result, 1, address);
        break;
    case 2:
        method = GetCorMethodSym(L"System.Threading.Interlocked", name, 3, 0, result, 2, address, value);
        break;
    case 3:
        method = GetCorMethodSym(L"System.Threading.Interlocked", name, 3, 0, result, 3, address, value, value);
        break;
    }
    Tuple *call = Tuple::ChangeToCall(t, 0x545, Tuple::MakeCodeAddr(0x505, method), 0xc);
    SymFree(address);
    if (count > 1)
        SymFree(value);
    return call;
}

// @ 0x101f3430 forced frame align pad; conv ?WvmLoMoveOpcode@@YIXPAUtagFUNC@@PAVTuple@@@Z dead=0
void WvmLoPopState(tagFUNC *func, Tuple *t)
{
    Tuple *leaf;
    Tuple *use = Tuple::FindUse(t, &leaf);
    Tuple *dst = t->dst;
    Tuple::RemoveSrc(use, leaf);
    Tuple::RemoveDst(t, dst);
    for (Tuple *src = use->src->next; src; src = src->next) {
        if (LeafKindMask(src) && Read_definition(src->sym)) {
            Tuple *def = Read_definition(src->sym);
            Tuple *value = def->src;
            if ((LeafKindMask(value) && Read_definition(value->sym)) || value->kind == 6) {
                Tuple *tmp = Tuple::MakeTmpVar(value->type);
                SymPromoteTmpvar(tmp->sym, 0);
                tagCORSIG *sig = WvmGetTypeSigSrc(def);
                if (sig) {
                    tagSYMBOL *symbol = tmp->sym->symbol;
                    symbol->flags = Read_flags(symbol) | 0x2000000;
                    symbol->signature = sig;
                }
                if (def->opcode == 0x50d)
                    leaf = Tuple::MakeUnary(0x510, value->type, tmp, value, Tuple::InsertBefore, def);
                else
                    leaf = Tuple::MakeMbUnary(0x525, value->type, tmp, value,
                                               Tuple::MakeIntConst(g_103fa10c, SizeOf(value->type)),
                                               Tuple::InsertBefore, def);
                Tuple::ReplaceSrc(def, value, tmp);
                WvmLoStatement(func, leaf);
            }
        }
    }
    WvmLoMoveOpcode(func, t);
}

// @ 0x101f2d10 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; frame align on
Tuple *WvmGenerateRotate(Tuple *value, Tuple *count, Tuple *where, int isLeft)
{
    unsigned short size = SizeOf(value->type);
    if (size != 1 && size != 2 && size != 4 && size != 8)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\lowerw.c", 0x893), __assume(0);  // it doesn't return
    TupleType type;
    switch (SizeOf(value->type)) {
    case 1:
        type = g_103fa110;
        break;
    case 2:
        type = g_103fa114;
        break;
    case 4:
        type = g_103fa118;
        break;
    default:
        type = g_103fa11c;
        break;
    }
    if (count->kind != 7) {
        Tuple *def = count->sym->definition;
        Tuple *constant = def->src;
        if (constant->kind == 7) {
            count = constant;
            Tuple::UnlinkSrc(def, count);
            Tuple::Remove(def, 0);
        } else {
            count = Tuple::MakeTmpBinary(0x531, g_103fa118, count,
                                         Tuple::MakeIntConst(g_103fa118, (int)(type.bits & 0xfff) * 8 - 1),
                                         Tuple::InsertBefore, where)->dst;
        }
    }
    if (count->kind == 7)
        count->constant &= (int)(type.bits & 0xfff) * 8 - 1;

    Tuple *var = Tuple::MakeTmpVar(type);
    Tuple::MakeUnary(0x510, type, var, value, Tuple::InsertBefore, where);
    Tuple *amount;
    if (count->kind != 7) {
        amount = Tuple::MakeTmpVar(g_103fa118);
        Tuple::MakeUnary(0x510, g_103fa118, amount, count, Tuple::InsertBefore, where);
    } else {
        amount = count;
    }
    unsigned long opcode = isLeft ? 0x537 : 0x530;
    Tuple *high = Tuple::MakeTmpBinary(opcode, type, var, amount, Tuple::InsertBefore, where);
    Tuple *rest;
    if (Read_kind(amount) != 7)
        rest = Tuple::MakeTmpBinary(0x52d, g_103fa118,
                                    Tuple::MakeIntConst(g_103fa118, BitsOf(type)), amount,
                                    Tuple::InsertBefore, where)->dst;
    else
        rest = Tuple::MakeIntConst(g_103fa118, BitsOf(type) - amount->constant);
    opcode = isLeft ? 0x530 : 0x537;
    Tuple *low = Tuple::MakeTmpBinary(opcode, type, var, rest, Tuple::InsertBefore, where);
    return Tuple::MakeTmpBinary(0x532, type, high->dst, low->dst, Tuple::InsertBefore, where);
}

tagBV *BvAllocPbv(tagMEMPOOL);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
void SbvOr(tagBV *, tagBV *);
void SbvMinus(tagBV *, tagBV *);
void SbvCopy(tagBV *, tagBV *);
unsigned char SbvCmp(tagBV *, tagBV *);
void SbvFreeList(tagBV *);
void SbvFree(tagBV *);

// Returning the mask keeps the original AND after the shift (docs/codegen.md).
static __forceinline unsigned SymbolKind(Tuple *t)
{
    unsigned mask = (1u << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline tagBV *newLiveSet()
{
    tagBV *set = BvAllocPbv(LivenessPool);
    set->pool = LivenessPool;
    return set;
}

static __forceinline bool covers(tagSYM *sym, tagSYM *part)
{
    long start = part->offset;
    return sym->offset <= start && sym->size + sym->offset >= part->size + start;
}

static __forceinline bool overlaps(tagSYM *sym, tagSYM *part)
{
    return sym == part || (sym->offset < part->size + part->offset && part->offset < sym->size + sym->offset);
}

// A definition kills only wholly covered aliases. A use reads every overlapping alias.
static __forceinline void collectLocal(tagBLOCK *b, tagBV *tracked)
{
    tagBV *gen = b->liveGen = newLiveSet();
    tagBV *kill = b->kill_28 = newLiveSet();
    b->liveIn_2c = newLiveSet();
    b->liveOut_30 = newLiveSet();
    for (Tuple *t = b->end->prev; t != b->begin; t = t->prev) {
        if (!(t->flags & 1))
            continue;
        for (Tuple *dst = t->dst; dst; dst = dst->next) {
            if (!SymbolKind(dst))
                continue;
            tagSYM *sym = dst->sym;
            if (!SbvTestBit(tracked, sym->base->index))
                continue;
            for (tagSYM *s = sym->base; s; s = s->nextEquiv) {
                if (covers(dst->sym, s)) {
                    SbvClrBit(gen, s->index);
                    SbvSetBit(kill, s->index);
                }
            }
        }
        for (Tuple *src = t->src; src; src = src->next) {
            if (!SymbolKind(src) || !(src->operandFlags & 0x4000))
                continue;
            tagSYM *sym = src->sym;
            if (!SbvTestBit(tracked, sym->base->index))
                continue;
            for (tagSYM *s = sym->base; s; s = s->nextEquiv)
                if (overlaps(s, src->sym))
                    SbvSetBit(gen, s->index);
        }
    }
    SbvCopy(b->liveIn_2c, gen);
}

static __forceinline void updateUses(tagBLOCK *b, tagBV *live, tagBV *tracked)
{
    SbvCopy(live, b->liveOut_30);
    for (Tuple *t = b->end->prev; t != b->begin; t = t->prev) {
        if (!(t->flags & 1))
            continue;
        for (Tuple *dst = t->dst; dst; dst = dst->next) {
            if (!SymbolKind(dst))
                continue;
            tagSYM *sym = dst->sym;
            if (!SbvTestBit(tracked, sym->base->index))
                continue;
            for (tagSYM *s = sym->base; s; s = s->nextEquiv)
                if (covers(dst->sym, s))
                    SbvClrBit(live, s->index);
        }
        for (Tuple *src = t->src; src; src = src->next) {
            if (!SymbolKind(src))
                continue;
            unsigned flags = src->operandFlags;
            if (!(flags & 0x4000) || !SbvTestBit(tracked, src->sym->base->index))
                continue;
            if (SbvTestBit(live, src->sym->index)) {
                src->operandFlags = flags & ~0x4000;
                continue;
            }
            for (tagSYM *s = src->sym->base; s; s = s->nextEquiv)
                if (overlaps(src->sym, s))
                    SbvSetBit(live, s->index);
        }
    }
}

// @ 0x101f2390 forced frame align pad; cse L5#12 off; cse L5#33 off; cse L25#9 off
void __fastcall WvmCanonLiveness(tagFUNC *func, tagBV *tracked)
{
    tagBV *live = newLiveSet();
    tagBLOCK *b;
    for (b = func->graph->first; b; b = b->next)
        collectLocal(b, tracked);

    int changed;
    do {
        changed = 0;
        for (b = func->graph->first; b; b = b->next) {
            SbvFreeList(live);
            for (FlowArc *arc = (FlowArc *)b->successors; arc; arc = arc->next)
                SbvOr(live, arc->target->liveIn_2c);
            if (!SbvCmp(live, b->liveOut_30)) {
                SbvCopy(b->liveOut_30, live);
                SbvMinus(live, b->kill_28);
                SbvOr(live, b->liveGen);
                SbvCopy(b->liveIn_2c, live);
                changed = 1;
            }
        }
    } while (changed);

    for (b = func->graph->first; b; b = b->next)
        updateUses(b, live, tracked);
    SbvFree(live);
    for (b = func->graph->first; b; b = b->next) {
        SbvFree(b->liveGen);
        SbvFree(b->kill_28);
        SbvFree(b->liveIn_2c);
        SbvFree(b->liveOut_30);
        b->liveGen = 0;
        b->kill_28 = 0;
        b->liveIn_2c = 0;
        b->liveOut_30 = 0;
    }
}
