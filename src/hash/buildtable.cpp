// build: ltcg /O2 /Oy- /Zc:wchar_t-
// hash.obj: builds the value hash table of a function. Every instruction's result is looked up (or entered) by
// opcode, type and operands; its destination is then rewritten to the symbol that stands for that value, and a
// temporary with a single use has the use rewritten as well.
#include "valuehash.h"
#include "block.h"
#include "context.h"

// The original's callers count on the registers that these four leave alone (hash.cpp, operand.cpp and
// builder_symbols.cpp have the matching texts).
__declspec(noinline) Tuple *HshOperand(Tuple *t)
{
    if (!t)
        return 0;
    if (t->kind <= 2) {
        if (t->operandFlags & 0x80)
            return 0;
    } else if (t->kind > 8)
        return 0;
    return t;
}
__declspec(noinline) unsigned HshGetLeafVal(Tuple *t)
{
    if (!t)
        return 0;
    unsigned char kind = t->kind;
    if (kind <= 3)
        return t->sym->id;
    if (kind == 4)
        return t->sym->offset;
    if (kind <= 6)
        return t->sym->id;
    if (kind == 7)
        return (unsigned char)t->offset;
    if (kind == 8)
        return (unsigned)t->sym;
    return (unsigned)t->sym;
}
struct FiberOption {
    int value;
};
extern FiberOption GenFiber;
__declspec(noinline) int MscCanCSEIntrin(unsigned short op, Tuple *)
{
    switch (op) {
    case 0x140:
        return !GenFiber.value;
    case 0x17b:
        return 0;
    default:
        return 0;
    }
}
struct Options {
    char field_0[0x3c0];
    int vex;
};
extern const unsigned long Vex_Opcodes[];
extern Options *g_module;
__declspec(noinline) unsigned long MapOpcode(unsigned long opcode)
{
    if (g_module->vex && opcode - 1 <= 0x4f3)
        return Vex_Opcodes[opcode];
    return opcode;
}
// A caller with any opcode, as the program has: with the one call below alone, the link would take the argument for a
// constant and drop it from the call.
void MapTupleOpcode(Tuple *t)
{
    t->opcode = MapOpcode(t->opcode);
}

// The helpers below are the texts of the functions of the same name (Tuple::FindUse, Tuple::ReplaceAndUnlinkSrc, ...),
// which the original has inlined here. The accessors promise a pointer that is not null; the repeated reads of the
// original (kind and next are read again after a branch) stay apart that way.
static __forceinline unsigned char KindOf(Tuple *t)
{
    __assume(t != 0);
    return t->kind;
}
static __forceinline unsigned char CountOf(Tuple *t)
{
    __assume(t != 0);
    return t->field_3c;
}
static __forceinline Tuple *NextOf(Tuple *t)
{
    __assume(t != 0);
    return t->next;
}
// The mask in a local, returned by value, keeps the full-width `and` of the original.
static __forceinline unsigned IsLeaf(Tuple *t)
{
    unsigned mask = (1u << KindOf(t)) & 0xffe;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline unsigned IsMemory(Tuple *t)
{
    unsigned mask = (1u << KindOf(t)) & 0x60;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline unsigned IsRegOrSym(Tuple *t)
{
    unsigned mask = (1u << KindOf(t)) & 6;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline unsigned short LineOf(Tuple *t)
{
    __assume(t != 0);
    return t->line;
}
static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    tlsContext.line = LineOf(t);
    if (LineOf(t))
        tlsContext.sourceLine = LineOf(t) + func->firstLine;
}

static __forceinline unsigned GetKey(unsigned long opcode, TupleType type)
{
    unsigned sum = opcode + (type.bits & 0xfff);
    for (int i = 0; State()->keySources[i]; ++i)
        sum += HshGetLeafVal(State()->keySources[i]);
    return sum % 101;
}

static __forceinline tagSBV *FindOrAddNode(tagBV *bv, unsigned bit)
{
    unsigned firstBit = bit & ~0x3f;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node) {
        if (node->firstBit >= firstBit) {
            if (node->firstBit == firstBit)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    node = SbvAlloc(bv);
    node->firstBit = firstBit;
    node->next = *link;
    *link = node;
    return node;
}
static __forceinline void SetBit(tagBV *bv, unsigned bit)
{
    FindOrAddNode(bv, bit)->bits |= BIT_masks[bit & 0x3f];
}
static __forceinline bool TestAndSetBit(tagBV *bv, unsigned bit)
{
    tagSBV *node = FindOrAddNode(bv, bit);
    unsigned __int64 old = node->bits;
    unsigned __int64 mask = BIT_masks[bit & 0x3f];
    node->bits |= mask;
    if (old & mask)
        return true;
    return false;
}

static __forceinline Tuple *UseLeaf(Tuple *leaf)
{
    if (IsLeaf(leaf)) {
        Tuple *own = leaf;
        if (leaf->operandFlags & 0x40)
            own = Tuple::Copy(leaf, MEMPOOL_0);
        own->operandFlags |= 0x40;
        leaf = own;
    }
    return leaf;
}
static __forceinline Tuple *UseSrcList()
{
    Tuple *head = UseLeaf(tlsContext.keySources[0]);
    Tuple *tail = head;
    for (int i = 1; State()->keySources[i]; ++i) {
        Tuple *leaf = Tuple::UseLeaf(State()->keySources[i]);
        tail->next = leaf;
        tail = leaf;
    }
    return head;
}
static __forceinline tagHASHENTRY *InsertEntry(unsigned slot, unsigned long opcode, TupleType type)
{
    tagHASHENTRY *entry = (tagHASHENTRY *)getmem(0xd, sizeof(tagHASHENTRY));
    tagSYM *sym = SymMakeHashVar(opcode == 0x53d ? g_103e79d4 : type);
    SetBit(tlsContext.tls_e2b0, sym->id);
    entry->sym = sym;
    sym->entry = entry;
    entry->opcode = opcode;
    entry->type = type;
    entry->src = UseSrcList();
    entry->next = ((tagHASHENTRY **)tlsContext.tls_e0f0)[slot];
    ((tagHASHENTRY **)tlsContext.tls_e0f0)[slot] = entry;
    ++((int &)tlsContext.tls_e284);
    if (opcode == 0x4fe) {
        sym->nextAddress = ((tagSYM *&)tlsContext.tls_e28c);
        ((tagSYM *&)tlsContext.tls_e28c) = sym;
        ++tlsContext.tls_e288;
    }
    return entry;
}
static __forceinline tagSYM *EnterLocal(unsigned long opcode, TupleType type)
{
    unsigned slot = GetKey(opcode, type);
    tagHASHENTRY *entry = HshFindEntry(slot, opcode, type);
    if (!entry)
        entry = InsertEntry(slot, opcode, type);
    entry->sym->entry = entry;
    return entry->sym;
}
// The symbol that stands for the value of `opcode` applied to a and b.
static __forceinline tagSYM *Enter(unsigned long opcode, TupleType type, Tuple *a, Tuple *b)
{
    if (opcode >= 0x53f && opcode <= 0x544)
        return HshEnterAssertion(opcode, type, a, b);
    HshMakeSrcList(2, a, b);
    return EnterLocal(opcode, type);
}

// Gives the address of a memory operand a hash symbol of its own.
static __forceinline void EnterAddress(Tuple *mem)
{
    TupleType type = mem->type;
    Tuple *offset = Tuple::MakeIntConst(g_103e79d0, (unsigned)mem->offset);
    HshMakeSrcList(2, mem->src, offset);
    unsigned slot = HshGetKey(0x4fe, type);
    tagHASHENTRY *entry = HshFindEntry(slot, 0x4fe, type);
    if (!entry)
        entry = HshInsertEntry(slot, 0x4fe, type);
    entry->sym->entry = entry;
    tagSYM *sym = entry->sym;
    if (!(offset->operandFlags & 0x40))
        Tuple::Free(offset);
    mem->sym = sym;
    tlsContext.tls_eac4->AddIndir(mem);
}

static __forceinline Tuple *MakeSym(TupleType type, tagSYM *sym)
{
    Tuple *p = tlsContext.freeTuples[0x2c];
    if (p) {
        tlsContext.freeTuples[0x2c] = p->next;
        memset(p, 0, 0x2c);
    } else {
        p = (Tuple *)getmem(0, 0x2c);
    }
    __assume(p != 0);
    p->allocationFlags |= 1;
    SymTuple *t = ::new (p) SymTuple;
    t->sym = sym;
    t->opcode = 0x4fc;
    t->type = type;
    return t;
}

static __forceinline tagSYM *SymOf(Tuple *t)
{
    __assume(t != 0);
    return t->sym;
}
static __forceinline bool RangesOverlap(tagSYM *a, tagSYM *b)
{
    return a == b || (a->offset < b->size + b->offset && b->offset < a->size + a->offset);
}
// The original compares the two symbols once more after their bases: the range test is a function of its own.
static __forceinline bool SymsOverlap(Tuple *a, tagSYM *b)
{
    return SymOf(a) == b || (SymOf(a)->base == b->base && RangesOverlap(SymOf(a), b));
}
static __forceinline Tuple *FindSrcSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->src; leaf; leaf = leaf->next) {
        if (IsRegOrSym(leaf) && SymsOverlap(leaf, sym))
            break;
    }
    return leaf;
}
// The next instruction that reads the symbol t writes; *use is the operand.
static __forceinline Tuple *FindUse(Tuple *t, Tuple **use)
{
    tagSYM *sym = t->dst->sym;

    for (Tuple *u = t->next; u; u = u->next) {
        if (u->IsInstr()) {
            Tuple *src = FindSrcSym(u, sym);
            if (src) {
                if (use)
                    *use = src;
                return u;
            }
        } else if (IsLeaf(u) && IsRegOrSym(u) && SymsOverlap(u, sym)) {
            if (use)
                *use = u;
            break;
        }
    }
    return 0;
}

static __forceinline Tuple *ReplaceAndUnlinkDst(Tuple *t, Tuple *old, Tuple *replacement)
{
    Tuple *leaf = Tuple::UseLeaf(replacement);
    leaf->next = old->next;
    old->next = leaf;
    Tuple *prev = 0;
    for (Tuple *p = t->dst; p && p != old; p = p->next)
        prev = p;
    if (prev)
        prev->next = leaf;
    else
        t->dst = leaf;
    old->next = 0;
    if (IsLeaf(old))
        old->operandFlags &= ~0x40;
    if (IsMemory(old))
        Tuple::UnlinkMemRefRegs(t, old);
    if (IsMemory(leaf) && !(leaf->operandFlags & 0x8000))
        Tuple::AppendSrcMemRefRegs(t, leaf);
    GCSetPtrRefTuple(t);
    return leaf;
}
static __forceinline Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *leaf)
{
    Tuple *result = ReplaceAndUnlinkDst(t, old, leaf);
    Tuple::Free(old);
    return result;
}

static __forceinline void ReplaceMemRefReg(Tuple *t, Tuple *from, Tuple *to)
{
    Tuple *parent;
    Tuple *ref = Tuple::FindMemRef(t, from, &parent);
    if (ref->src == from)
        ref->src = to;
    else
        ref->dst = to;
    from->operandFlags &= ~0x80;
    to->operandFlags |= 0x80;
}
static __forceinline Tuple *ReplaceAndUnlinkSrc(Tuple *t, Tuple *old, Tuple *leaf)
{
    int gcPtr = 0;
    if (old->kind == 6 && leaf->kind == 6 && (old->flags & 0x80))
        gcPtr = 1;
    if (IsLeaf(leaf))
        leaf = Tuple::UseLeaf(leaf);
    leaf->next = old->next;
    old->next = leaf;
    if (IsLeaf(old) && (old->operandFlags & 0x80))
        ReplaceMemRefReg(t, old, leaf);

    Tuple *prev = 0;
    for (Tuple *p = t->src; p && p != old; p = p->next)
        prev = p;
    if (prev)
        prev->next = old->next;
    else
        t->src = old->next;
    old->next = 0;
    if (IsLeaf(old))
        old->operandFlags &= ~0x40;
    if (IsMemory(old))
        Tuple::UnlinkMemRefRegs(t, old);
    if (IsLeaf(leaf) && IsMemory(leaf) && !(leaf->operandFlags & 0x8000))
        Tuple::AppendSrcMemRefRegs(t, leaf);
    if (gcPtr)
        leaf->set_isGcPtrRef(1);
    return leaf;
}
static __forceinline Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *leaf)
{
    Tuple *result = ReplaceAndUnlinkSrc(t, old, leaf);
    Tuple::Free(old);
    return result;
}
static __forceinline void ChangeLeafType(Tuple *leaf, TupleType type)
{
    switch (leaf->kind) {
    case 1:
    case 2:
        leaf->sym = SymMakeEquiv(leaf->sym, type, 0, 0);
        break;
    case 3:
    case 4:
    case 6:
        break;
    case 7:
        leaf->value = Tuple::FixIval(leaf->value, type);
        break;
    default:
        __assume(0);
    }
    leaf->type = type;
}
static __forceinline void MarkAsConverted(Tuple *t)
{
    if (t->kind != 2)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\hash.c", 0xe8);
    if (TestAndSetBit(tlsContext.tls_eac0, t->sym->id))
        SetBit(tlsContext.tls_eabc, t->sym->id);
}
static __forceinline void FixDst(tagFUNC *func, Tuple *leaf, Tuple *t)
{
    Tuple *dst = t->dst;
    if (IsRegOrSym(dst) && dst->sym->definition) {
        tagSYM *base = dst->sym->base;
        Tuple *use;
        Tuple *instr = FindUse(t, &use);
        ReplaceDst(t, dst, leaf);
        TupleType type = use->type;
        leaf = ReplaceSrc(instr, use, leaf);
        if (type.bits != g_103e79d4.bits)
            ChangeLeafType(leaf, type);
        SymFree(base);
        MarkAsConverted(leaf);
    } else {
        SetLine(func, t);
        Tuple::MakeUnary(0x510, t->type, dst, leaf, Tuple::InsertAfter, t);
        Tuple::ReplaceDst(t, dst, leaf);
    }
    if (t->flags & 0x80)
        leaf->sym->field_a |= 0x40;
}

// @ 0x100a4b80 forced 0,1,2,139,3,4,5,6,7,8,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,143,32,33,34,113,35,49,50,51,112,36,37,167,38,39,100,101,102,40,41,42,43,44,45,46,47,55,56,57,58,59,60,61,62,63,64,65,66,68,69,70,99,71,72,73,74,75,76,77,78,79,81,82,83,84,116,117,118,85,86,87,88,115,89,114,90,91,92,93,94,95,96,97,98,136,155,146,147,160,161,162,163,164,52,53,54,9,10,11,13,169,119,120,106,109,156,123,124,125,129,126,128,127,140,12,130,131,133,134,132,107,108,148,149,141,157,142,144,145,150,151,158,159,138,154~,137,103,104,105,121,122,153,152,31,135,110,111/165,166,168,48,170,171,172,173,174,175,176,177,178,179,180,67,181,182,183,184,185,80,186,187,188,189,190,191,192; frame align on; prio _opcode$1 first; prio _t$1 first; prio _constant$1 first; swap 473; swap 608; swap 634; reg s3475 esi; reg _use$1#4 ecx; reg _link$1#2 edx; prio _tail$1 100; prio s3478 165; prio t2989 last; prio t2947 212; spill t2947; slot _slot$1$11773 -48; slot _own$1$11793 -40; slot _link$1$11788 -40; swap 497; counts entry=18180 fill L2#1=2/75 @3=0 @4=22 L6#1=479/846 L10#1=116476/119620 L11#1=94/15 L14#1=15097/2334 L17#1=903/135 vflags@1=2 v@1=2:303,4:0,6:1,8:2,10:2,12:1,13:277 L25#1=6/1 L27#1=4716/1970 L29#1=2257/4413 L29#2=570/2 L44#1=12373/408 L49#1=2843/1417 L49#2=986/14 L49#3=63/2113 L55#1=3151/323 L60#1=12/3071 L68#1=933/67 L68#2=42/3164 L68#3=100/64 L68#4=939/61 L68#5=26/974 L77#1=99/1 L77#2=391/485 L77#3=477/255 L79#1=7089/21662 L81#1=19744/45104 L103#1=7/41 @335=0 @336=16 L104#1=277/611; lines docs/forced/100a4b80.txt
void HshBuildTable(tagFUNC *func)
{
    for (Tuple *t = func->graph->entry->first; t; t = t->next) {
        Tuple *use;                                // both reads below fill this one
        SetLine(func, t);

        if (t->IsInstr()) {
            // the memory operands of the sources, then of the destinations
            int lists = 0;
            for (Tuple *o = t->src;; o = o->next) {
                if (!o) {
                    if (lists++ != 0)
                        break;
                    o = t->dst;
                    if (!o)
                        break;
                }
                if (IsMemory(o))
                    EnterAddress(o);
            }
        }

        switch (t->kind) {
        case 0xc: {
            unsigned long opcode = t->opcode;
            if (opcode == 0x50d)
                break;
            if (opcode == 0x510) {
                // a copy into a temporary with one use: hash the source and let the use read the hash symbol
                if (IsRegOrSym(t->dst) && t->dst->sym->definition) {
                    Tuple *user = Tuple::FindUse(t, &use);
                    TupleType valueType = t->type;
                    Tuple *source = HshOperand(t->src);
                    Tuple *value = Tuple::MakeHshSym(0x51a, valueType, source, 0);
                    tagSYM *sym = t->dst->sym;
                    Tuple::ReplaceDst(t, t->dst, value);
                    TupleType type = use->type;
                    Tuple *leaf = Tuple::ReplaceSrc(user, use, value);
                    Tuple::ChangeLeafType(leaf, type);
                    SymFree(sym->base);
                    HshMarkAsConvertedFromSDSU(leaf);
                }
                break;
            }
            if (opcode == 0x53d) {
                HshCompareAssertion(t);
                break;
            }
            // x - constant becomes x + -constant
            if (opcode == 0x52d && t->type.BaseType() == 1 && KindOf(NextOf(t->src)) == 7) {
                Tuple *constant = NextOf(t->src);
                constant->value = -constant->value;
                t->opcode = MapOpcode(0x52c);
                opcode = 0x52c;
            }
            if (Tuple::QuerySideEffectHelper(t, 1))
                break;

            TupleType type = t->type;
            Tuple *a = HshOperand(t->src);
            Tuple *b = a ? HshOperand(t->src->next) : 0;
            FixDst(func, MakeSym(type, Enter(opcode, type, a, b)), t);
            break;
        }

        case 0x12:
            // an intrinsic that can be shared is entered with its arguments; the others are treated as calls
            if (((Intrin_attrs[t->intrinNum].flags & 0x40) || MscCanCSEIntrin(t->intrinNum, t)) &&
                MscWantToCSEIntrin(t) && t->dst && !Tuple::QuerySideEffectDst(t->dst)) {
                Tuple *leaf = Tuple::MakeSym(0x4fc, t->type, HshEnterArgList(t));
                HshFixDst(func, leaf, t);
                break;
            }
            // fall through
        case 0xd:
        case 0xe:
        case 0x15:
            if (t->dst && IsRegOrSym(t->dst) && t->dst->sym->definition) {
                Tuple::FindUse(t, &use);
                if (use->operandFlags & 0x80) {
                    Tuple::ChangeSDSUtoSDMU(t);
                    if (t->kind == 0xe)
                        t->dst->sym->field_b |= 4;
                }
            }
            break;

        case 0x10: {
            Tuple *def = t->src->sym->definition;
            Tuple *a = HshOperand(def->src);
            Tuple *b = HshOperand(def->src->next);
            Tuple *c = HshOperand(t->src->next);
            Tuple *d = HshOperand(c->next);
            tagSYM *sym = HshEnterSrcList(0x552, t->type, 6, a, b, c, d,
                                          Tuple::MakeIntConst(g_103e79d0, (int)CountOf(t)),
                                          Tuple::MakeIntConst(g_103e79d0, def->type.bits));
            Tuple *leaf = Tuple::MakeSym(0x4fc, t->type, sym);
            HshFixDst(func, leaf, t);
            break;
        }
        }
    }

    for (Tuple *t = func->graph->entry->first; t; t = t->next) {
        if (t->opcode == 0x510)
            HshEnterAssign(t, 1);
    }
    HshBuildKillLists();
    tlsContext.line = 0;
}
