// build: /O2 /Oy-
// Reconstructs flat instruction tuples from an optimized expression tree (optimize.obj).
extern "C" void *__cdecl memset(void *, int, unsigned);
inline void *__cdecl operator new(unsigned, void *p) { return p; }
inline void __cdecl operator delete(void *, void *) {}

enum tagMEMPOOL { MP_HEAP = 0 };

struct tagSYM;
struct tagSYMBOL;
struct tagBV;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
};

class Tuple {
public:
    void *vtable;                   // +0x00
    Tuple *next;                    // +0x04
    unsigned long opcode;           // +0x08
    unsigned char kind;             // +0x0c
    unsigned char flags;            // +0x0d: 1 = TUPLE_IS_INSTR, 0x80 = GC ptr ref
    unsigned char allocationFlags;  // +0x0e: 1 = allocated node
    unsigned char condition;        // +0x0f
    TupleType type;                 // +0x10
    int field_14;                   // +0x14
    union {
        Tuple *prev;                // +0x18
        unsigned weight;            // +0x18: left-weight in tree form
    };
    unsigned operandFlags;          // +0x1c: 0x40 = in use, 0x80 = aux/addr, 0x100 = volatile PAS, 0x8000 = detached memref
    unsigned short line;            // +0x20
    unsigned short field_22;        // +0x22
    union {
        tagSYM *sym;                // +0x24: leaf symbol
        struct {
            unsigned char mode;     // +0x24: 1 = keep as instr, 2 = pure tree
            unsigned char field_25; // +0x25: CSE/flags byte copied across RdrAddCvts
        };
    };
    tagSYM *reg;                    // +0x28: leaf register
    int field_2c;                   // +0x2c
    Tuple *src;                     // +0x30
    Tuple *dst;                     // +0x34
    int field_38;                   // +0x38
    int field_3c;                   // +0x3c
    unsigned field_40;              // +0x40: call flags (0xc)
    int field_44;                   // +0x44
    unsigned short intrinNum;       // +0x48
    unsigned short field_4a;        // +0x4a

    Tuple() {}
    Tuple(unsigned char k) { kind = k; }

    unsigned char get_kind();
    tagSYM *get_sym();
    void set_isGcPtrRef(unsigned char v);

    static Tuple *__fastcall UseLeaf(Tuple *t);
    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static void __fastcall Free(Tuple *t);
    static void __fastcall Unlink(Tuple *t);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static Tuple *__fastcall AppendSrc(Tuple *t, Tuple *src);
    static Tuple *__fastcall AppendDst(Tuple *t, Tuple *dst);
    static Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *oldSrc, Tuple *newSrc);
    static Tuple *__fastcall ReplaceDst(Tuple *t, Tuple *oldDst, Tuple *newDst);
    static Tuple *__fastcall MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                           void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src,
                                          void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeExcept(unsigned long code, TupleType type);
    static void __fastcall CopyDebugTags(Tuple *dst, Tuple *src);
    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static unsigned char __fastcall QuerySideEffectHelper(Tuple *t, unsigned char);
    static void __fastcall AttachInstrMemRefRegs(Tuple *t);
    static void __fastcall DetachInstrMemRefRegs(Tuple *t);
    static void __fastcall AppendSrcInstrMemRefRegs(Tuple *t);
    static void __fastcall AppendSrcMemRefRegs(Tuple *t, Tuple *memref);
    static Tuple *__fastcall AppendMemRefReg(Tuple *t, Tuple *reg);
    static void __fastcall UnlinkMemRefRegs(Tuple *t, Tuple *memref);
    static Tuple *__fastcall GetListTail(Tuple *list);
    static Tuple *__fastcall GetListTailBeforeVolatilePas(Tuple *list);
};

class RegTuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;                    // +0x04
    unsigned long opcode;           // +0x08
    unsigned char kind;             // +0x0c
    unsigned char flags;            // +0x0d
    unsigned char allocationFlags;  // +0x0e
    unsigned char condition;        // +0x0f
    TupleType type;                 // +0x10
    int field_14;                   // +0x14
    Tuple *prev;                    // +0x18
    unsigned operandFlags;          // +0x1c
    unsigned short line;            // +0x20
    unsigned short field_22;        // +0x22
    tagSYM *sym;                    // +0x24
    tagSYM *reg;                    // +0x28
    RegTuple() { kind = 1; }
};

struct tagSYM {
    TupleType type;                 // +0x00
    tagSYMBOL *symbol;              // +0x04
    unsigned char kind;             // +0x08: 3 = tmp
    unsigned char field_9;          // +0x09
    unsigned char flags;            // +0x0a: 0x40 = GC ptr ref
    unsigned char field_b;          // +0x0b
    tagSYM *base;                   // +0x0c
    tagSYM *part;                   // +0x10: next sub-symbol / non-zero triggers SymSetSyDef
    int field_14;                   // +0x14
    Tuple *def;                     // +0x18: defining tuple
    int field_1c;                   // +0x1c
    unsigned long number;           // +0x20: key for SbvClrBit
    unsigned size;                  // +0x24
    int field_28;                   // +0x28
    tagSYM *freeNext;               // +0x2c
    unsigned char alignment;        // +0x30
};

struct tagBESYMTAB {
    char field_0[0x2c];
    tagSYM *freeTemps;              // +0x2c
    tagSYM *freeFrame;              // +0x30
    tagSYM *freeGlobals;            // +0x34
    tagSYM *freeOther;              // +0x38
    char field_3c[4];
    tagBV *frameKeys;               // +0x40
    tagBV *globalKeys;              // +0x44
    tagBV *field_48;                // +0x48
};

struct tagMOD {
    char field_0[0x388];
    unsigned char flags_388;        // +0x388: bit 2 = reverse call args on non-x86 / convention flag
};

struct tagINTR_INFO {
    unsigned __int64 attrs;
    char pad[0x10];
};

struct ThreadState {
    char field_0[0x7ac];
    Tuple *freeRegTuples;           // +0x7ac
    char field_7b0[0x11534 - 0x7b0];
    tagBESYMTAB *symtab;            // +0x11534
};

struct ThreadState8 {
    char field_0[0x848];
    tagMOD *module;                 // +0x848 (TLS +0x850)
    char field_84c[0xf6dc - 0x84c];
    Tuple *insertPoint;             // +0xf6dc (TLS +0xf6e4)
};

extern __declspec(thread) ThreadState tls_0;
extern __declspec(thread) ThreadState8 tls_8;
extern const tagINTR_INFO Intrin_attrs[];
extern TupleType g_103e8204;

tagSYM *__fastcall SymAlloc(unsigned char pool);
void __fastcall SymFree(tagSYM *sym);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *def);
void __fastcall SSSetBESym(tagSYMBOL *sym, tagSYM *beSym);
void __fastcall SbvClrBit(tagBV *bv, unsigned long bit);
char *__fastcall getmem(unsigned pool, unsigned bytes);
Tuple *__fastcall OptRebuildSrc(Tuple *t);
Tuple *__fastcall OptRebuildTuples(Tuple *t);
int __fastcall OptCmpHashVal(Tuple *a, Tuple *b);
void __fastcall OptChangeDstType(Tuple *dst, TupleType type);
void __fastcall OptChangeSrcType(Tuple *src, TupleType type);
Tuple *__fastcall RdrAddCvts(Tuple **leafPtr, TupleType type, Tuple **where);
int __fastcall MscIsTupCopy(Tuple *t, int flag);

enum {
    OPCOUNT = 0x4f5,
    OPARG = 0x50d,
    OPASSIGN = 0x510,
    OPLOAD = 0x512,
    OPSTORE = 0x513,
    OPCONVERT = 0x514,
    OPPAREN = 0x517,
    OPCALL = 0x545,
    OPQUESTION = 0x552,
    OPINTRINSIC = 0x553,
    OPNOP = 0x577,
    TUPLE_IS_INSTR = 1,
    KIND_REG = 1,
    KIND_MEM = 5,
    KIND_CALL = 0x0e,
    KIND_INTRIN = 0x12,
};

static __forceinline int KindMask(unsigned char kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsRegOrVar(Tuple *t)
{
    return KindMask(t->kind, 6) != 0;
}

static __forceinline bool IsMemRef(Tuple *t)
{
    return KindMask(t->kind, 0x60) != 0;
}

static __forceinline bool IsLeaf(Tuple *t)
{
    return KindMask(t->kind, 0xffe) != 0;
}

static __forceinline bool HasDef(Tuple *t)
{
    return t && IsRegOrVar(t) && t->sym->def;
}

static __forceinline bool IsAuxiliary(Tuple *t)
{
    return (IsLeaf(t) && (t->operandFlags & 0x80)) || t->kind == 0x0b || t->kind == 0x0a;
}

static __forceinline void SetDef(tagSYM *sym, Tuple *def)
{
    if (sym->base->part)
        SymSetSyDef(sym, def);
    else
        sym->def = def;
}

static __forceinline unsigned char EncodeAlignment(unsigned bytes)
{
    unsigned bits = 0;
    while (bytes >>= 1)
        ++bits;
    unsigned char result = (unsigned char)bits;
    return ++result;
}

static __forceinline unsigned char RestrictAlignment(unsigned char alignment, TupleType type)
{
    if ((type.BaseType() == 6 || type.BaseType() == 7) &&
        (1i64 << (unsigned char)(alignment - 1)) > 8)
        return EncodeAlignment(8);
    return alignment;
}

static __forceinline tagSYM *MakeTmpRegSym(TupleType type)
{
    tagSYM *sym = SymAlloc(3);
    sym->type = type;
    sym->size = type.bits & 0xfff;
    sym->kind = 3;
    sym->base = sym;
    unsigned char alignment = ((unsigned short)type.bits & 0xfff)
        ? EncodeAlignment((type.bits & 0xfff) * 2 - 1) : EncodeAlignment(8);
    sym->alignment = RestrictAlignment(alignment, type);
    return sym;
}

static __forceinline RegTuple *AllocRegTuple()
{
    Tuple *p = tls_0.freeRegTuples;
    if (p) {
        tls_0.freeRegTuples = p->next;
        memset(p, 0, sizeof(RegTuple));
    } else {
        p = (Tuple *)getmem(MP_HEAP, sizeof(RegTuple));
    }
    __assume(p != 0);
    p->allocationFlags |= 1;
    return ::new(p) RegTuple;
}

static __forceinline Tuple *MakeTmpRegTuple(TupleType type)
{
    TupleType saved = type;
    tagSYM *sym = MakeTmpRegSym(saved);
    RegTuple *dst = AllocRegTuple();
    dst->opcode = 0x4fb;
    dst->type = saved;
    dst->sym = sym;
    dst->reg = sym;
    return reinterpret_cast<Tuple *>(dst);
}

static __forceinline Tuple *UseLeafInline(Tuple *leaf)
{
    if (IsLeaf(leaf)) {
        if (leaf->operandFlags & 0x40)
            leaf = Tuple::Copy(leaf, MP_HEAP);
        leaf->operandFlags |= 0x40;
    }
    return leaf;
}

static __forceinline void InsertBeforeInline(Tuple *where, Tuple *t)
{
    t->prev = where->prev;
    where->prev = t;
    t->next = where;
    t->prev->next = t;
}

static __forceinline void SymFreeInline(tagSYM *s)
{
    tagSYMBOL *symbol = s->symbol;
    unsigned char kind = s->kind;
    if (symbol)
        SSSetBESym(symbol, 0);
    do {
        tagSYM *next = s->part;
        unsigned long number = s->number;
        s->kind = 16;
        switch (kind) {
        case 3:
            s->freeNext = tls_0.symtab->freeTemps;
            tls_0.symtab->freeTemps = s;
            break;
        case 4:
        case 5:
            SbvClrBit(tls_0.symtab->frameKeys, number);
            s->freeNext = tls_0.symtab->freeFrame;
            tls_0.symtab->freeFrame = s;
            break;
        case 7:
        case 8:
            SbvClrBit(tls_0.symtab->globalKeys, number);
            SbvClrBit(tls_0.symtab->field_48, number);
            s->freeNext = tls_0.symtab->freeGlobals;
            tls_0.symtab->freeGlobals = s;
            break;
        case 9:
        case 10:
        case 11:
            s->freeNext = tls_0.symtab->freeOther;
            tls_0.symtab->freeOther = s;
            break;
        default:
            __assume(0);
        }
        s = next;
    } while (s);
}

static __forceinline Tuple *TailBeforeAuxiliaries(Tuple *list)
{
    if (!list || IsAuxiliary(list))
        return 0;
    Tuple *tail = list;
    while (tail) {
        Tuple *following = tail->next;
        if (!following || IsAuxiliary(following))
            return tail;
        tail = following;
    }
    return 0;
}

static __forceinline void AppendSrcInline(Tuple *t, Tuple *src)
{
    Tuple *leaf = IsLeaf(src) ? Tuple::UseLeaf(src) : src;
    Tuple *rest = t->src;
    Tuple *after;
    if (IsAuxiliary(leaf)) {
        if (t->kind == KIND_CALL && (leaf->kind != 0x0b || !(leaf->operandFlags & 0x100)))
            after = Tuple::GetListTailBeforeVolatilePas(rest);
        else
            after = Tuple::GetListTail(rest);
    } else if (t->kind == KIND_CALL && leaf->kind == KIND_REG && leaf->reg && leaf->reg->kind == KIND_REG) {
        after = Tuple::GetListTailBeforeVolatilePas(rest);
    } else {
        after = TailBeforeAuxiliaries(rest);
    }
    if (after) {
        rest = after->next;
        after->next = leaf;
    } else {
        t->src = leaf;
    }
    if (IsMemRef(leaf) && !(leaf->operandFlags & 0x8000))
        Tuple::AppendSrcMemRefRegs(t, leaf);
    if (rest) {
        Tuple *tail = leaf;
        while (tail->next)
            tail = tail->next;
        tail->next = rest;
    }
}

static __forceinline void GCSetPtrRefTupleInline(Tuple *t)
{
    switch (t->opcode) {
    case 0x32:
    case 0x53d:
        if (IsRegOrVar(t->src) && (t->src->sym->flags & 0x40))
            t->set_isGcPtrRef(1);
        break;
    case OPASSIGN:
    case OPLOAD:
        if (IsRegOrVar(t->src) && (t->src->sym->flags & 0x40))
            t->set_isGcPtrRef(1);
        if (t->src->flags & 0x80)
            t->set_isGcPtrRef(1);
        // fall through
    case OPCALL:
    case OPINTRINSIC:
        if (IsRegOrVar(t->dst)) {
            if (t->flags & 0x80)
                t->dst->sym->flags |= 0x40;
            if (t->dst->sym->flags & 0x40)
                t->set_isGcPtrRef(1);
        }
        break;
    }
}

static __forceinline void ReplaceDstInline(Tuple *t, Tuple *oldDst, Tuple *newDst)
{
    Tuple *leaf = Tuple::UseLeaf(newDst);
    leaf->next = oldDst->next;
    oldDst->next = leaf;
    Tuple *prev = 0;
    for (Tuple *p = t->dst; p && p != oldDst; p = p->next)
        prev = p;
    if (prev)
        prev->next = oldDst->next;
    else
        t->dst = oldDst->next;
    oldDst->next = 0;
    if (IsLeaf(oldDst))
        oldDst->operandFlags &= ~0x40;
    if (IsMemRef(oldDst))
        Tuple::UnlinkMemRefRegs(t, oldDst);
    if (IsMemRef(leaf) && !(leaf->operandFlags & 0x8000))
        Tuple::AppendSrcMemRefRegs(t, leaf);
    GCSetPtrRefTupleInline(t);
    Tuple::Free(oldDst);
}

static __forceinline void AttachInstrMemRefRegsInline(Tuple *instr)
{
    int found = 0;
    for (Tuple *p = instr->dst; p; p = p->next) {
        if (IsMemRef(p)) {
            p->operandFlags &= ~0x8000;
            found = 1;
        }
    }
    for (Tuple *p = instr->src; p; p = p->next) {
        if (IsMemRef(p)) {
            p->operandFlags &= ~0x8000;
            found = 1;
        }
    }
    if (found) {
        for (Tuple *p = instr->src; p; p = p->next) {
            if (IsMemRef(p) && !(p->operandFlags & 0x8000)) {
                if (p->src && p->src->kind != 7) {
                    p->src->operandFlags &= ~0x40;
                    Tuple::AppendMemRefReg(instr, p->src);
                }
                if (p->dst) {
                    p->dst->operandFlags &= ~0x40;
                    Tuple::AppendMemRefReg(instr, p->dst);
                }
            }
        }
        for (Tuple *p = instr->dst; p; p = p->next) {
            if (IsMemRef(p) && !(p->operandFlags & 0x8000))
                Tuple::AppendSrcMemRefRegs(instr, p);
        }
    }
}

static __forceinline bool IsReverseOrderIntrinsic(unsigned short intrin)
{
    unsigned attr = (unsigned)Intrin_attrs[intrin].attrs & 0xf;
    return attr != 1 && attr != 2 && attr != 6 && attr != 7 && attr != 4 && attr != 8;
}

static __forceinline bool ShouldReverseArgs(Tuple *t)
{
    unsigned char kind = t->kind;
    if (kind == KIND_CALL || (kind == KIND_INTRIN && IsReverseOrderIntrinsic(t->intrinNum))) {
        if (!(tls_8.module->flags_388 & 4) || (kind == KIND_CALL && !(t->field_40 & 0xc)))
            return true;
    }
    return false;
}

static __forceinline Tuple *ReverseListInline(Tuple *list)
{
    Tuple *prev = 0;
    while (list) {
        Tuple *next = list->next;
        list->next = prev;
        prev = list;
        list = next;
    }
    return prev;
}

static __forceinline bool IsCommutativeForRebuild(Tuple *t)
{
    switch (t->opcode) {
    case 0x52c: case 0x52d: case 0x52e:
    case 0x530: case 0x531: case 0x532: case 0x533: case 0x534:
    case 0x535: case 0x536: case 0x537: case 0x538:
    case 0x53d:
    case 0x53f: case 0x540: case 0x541: case 0x542: case 0x543: case 0x544:
        return true;
    }
    if (t->kind == KIND_INTRIN && (Intrin_attrs[t->intrinNum].attrs & 0x400000))
        return true;
    return false;
}

static __forceinline void RebuildSrcInPlace(Tuple *parent, Tuple *s)
{
    if (IsRegOrVar(s)) {
        if (s->sym->def) {
            Tuple *r = OptRebuildTuples(s->sym->def);
            if (IsLeaf(r)) {
                if (!TupleType::EquivType(s->type, r->type))
                    OptChangeSrcType(r, s->type);
                Tuple::ReplaceSrc(parent, s, r);
            }
        }
    } else if (IsMemRef(s)) {
        if (HasDef(s->dst) || HasDef(s->src)) {
            if (HasDef(s->dst)) {
                Tuple *r = OptRebuildTuples(s->dst->sym->def);
                if (IsLeaf(r)) {
                    Tuple::Free(s->dst);
                    s->dst = r;
                    Tuple::AppendSrcMemRefRegs(parent, s);
                }
            }
            if (HasDef(s->src)) {
                Tuple *r = OptRebuildTuples(s->src->sym->def);
                if (IsLeaf(r)) {
                    Tuple::Free(s->src);
                    s->src = r;
                    Tuple::AppendSrcMemRefRegs(parent, s);
                }
            }
        }
    }
}

static __forceinline Tuple *OptRebuildSrcInline(Tuple *s)
{
    if (IsLeaf(s)) {
        s->operandFlags &= ~0x40;
        if (IsRegOrVar(s)) {
            if (s->sym->def)
                OptRebuildTuples(s->sym->def);
        } else if (IsMemRef(s) && (HasDef(s->dst) || HasDef(s->src))) {
            if (HasDef(s->dst))
                OptRebuildTuples(s->dst->sym->def);
            if (HasDef(s->src))
                OptRebuildTuples(s->src->sym->def);
        }
    } else {
        s = OptRebuildTuples(s);
        if (s->flags & TUPLE_IS_INSTR)
            s = s->dst;
    }
    return s;
}

// @ 0x100a9020 open 84% layout: whole body (mode==1, mode!=1, and all cold paths; 41/42 callees and 85/86 calls match, sub esp 0x34 matches); left: frame align on (and esp, -8), PGO hot/cold block order, Intrin_attrs 6-way check expansion, OptRebuildSrc tail-merge (3 vs 4), and regalloc
Tuple *__fastcall OptRebuildTuples(Tuple *t)
{
    unsigned char mode = t->mode;
    t->mode = 0;

    if (mode == 1) {
        int foundMem = 0;
        for (Tuple *p = t->dst; p; p = p->next) {
            if (IsMemRef(p)) {
                p->operandFlags &= ~0x8000;
                foundMem = 1;
            }
        }
        for (Tuple *p = t->src; p; p = p->next) {
            if (IsMemRef(p)) {
                p->operandFlags &= ~0x8000;
                foundMem = 1;
            }
        }
        if (foundMem)
            Tuple::AppendSrcInstrMemRefRegs(t);

        if (ShouldReverseArgs(t))
            t->src = ReverseListInline(t->src);

        if (IsCommutativeForRebuild(t) &&
            OptCmpHashVal(t->src, t->src->next) > 0 &&
            t->type.BaseType() != 5) {
            Tuple *s1 = t->src;
            Tuple *s2 = s1->next;
            RebuildSrcInPlace(t, s2);
            RebuildSrcInPlace(t, s1);
        } else {
            Tuple *next;
            for (Tuple *s = t->src; s; s = next) {
                next = s->next;
                if (IsRegOrVar(s) && s->sym->def) {
                    Tuple *r = OptRebuildTuples(s->sym->def);
                    if (IsLeaf(r)) {
                        if (!TupleType::EquivType(s->type, r->type))
                            OptChangeSrcType(r, s->type);
                        Tuple::ReplaceSrc(t, s, r);
                    }
                }
            }
        }

        if (ShouldReverseArgs(t))
            t->src = ReverseListInline(t->src);

        InsertBeforeInline(tls_8.insertPoint, t);
        return t;
    }

    Tuple *origDst = t->dst;
    Tuple *otherDst = origDst->next;
    origDst->operandFlags &= ~0x40;
    if (otherDst)
        origDst->next = 0;

    Tuple *newDst = MakeTmpRegTuple(origDst->type);
    newDst = UseLeafInline(newDst);
    t->dst = newDst;
    SetDef(newDst->sym, t);

    unsigned long origOpcode = t->opcode;
    int splitAt;
    switch (origOpcode) {
    case OPINTRINSIC:
        splitAt = 0;
        for (Tuple *p = t->src; p; p = p->next)
            ++splitAt;
        break;
    case OPQUESTION:
        if (t->src->next->next->next && t->src->next->next->next->kind == 7)
            splitAt = 5;
        else
            splitAt = 3;
        break;
    case 0x50d: case 0x50f: case 0x510: case 0x512: case 0x513:
    case 0x514: case 0x515: case 0x516: case 0x517: case 0x518:
    case 0x519: case 0x51c: case 0x51d: case 0x524: case 0x525:
    case 0x528: case 0x547: case 0x550: case 0x58e:
        splitAt = 1;
        break;
    default:
        splitAt = 2;
        break;
    }

    Tuple *srcList = t->src;
    int idx = 0;
    t->src = 0;
    Tuple *cur = t;

    if (IsCommutativeForRebuild(t) &&
        srcList->weight < srcList->next->weight &&
        t->type.BaseType() != 5) {
        Tuple *s2 = OptRebuildSrc(srcList->next);
        Tuple *s1 = OptRebuildSrc(srcList);
        s1->next = 0;
        s2->next = 0;
        Tuple::AppendSrc(cur, s1);
        Tuple::AppendSrc(cur, s2);
    } else {
        Tuple *next;
        for (Tuple *s = srcList; s; s = next) {
            next = s->next;
            s->next = 0;
            if (idx == splitAt) {
                Tuple::AttachInstrMemRefRegs(cur);
                Tuple::InsertBefore(tls_8.insertPoint, cur);
            }
            s = OptRebuildSrcInline(s);
            if (idx == splitAt) {
                cur = Tuple::MakeTmpBinary(origOpcode, t->type, cur->dst, s, 0, 0);
                Tuple::CopyDebugTags(cur, t);
                idx = 2;
                continue;
            }
            if (origOpcode == OPCONVERT) {
                unsigned short savedLine = cur->line;
                Tuple *tmp = RdrAddCvts(&s, cur->type, &tls_8.insertPoint->prev);
                if (tmp)
                    tmp->field_25 = t->field_25;
                Tuple::Free(t);
                if (!tmp) {
                    if (HasDef(s) && ((1 << origDst->get_kind()) & 6) && origDst->get_sym()->def) {
                        Tuple *sDef = s->sym->def;
                        if (!(s->operandFlags & 0x40))
                            Tuple::Free(s);
                        Tuple *newCopy = Tuple::Copy(origDst, MP_HEAP);
                        OptChangeDstType(newCopy, sDef->type);
                        origDst->reg = newCopy->reg;
                        SymFree(sDef->dst->sym->base);
                        Tuple::ReplaceDst(sDef, sDef->dst, newCopy);
                        SetDef(newCopy->sym, sDef);
                        return origDst;
                    }
                    tmp = Tuple::MakeTmpUnary(OPASSIGN, s->type, s, 0, 0);
                } else if (tmp != s->sym->def) {
                    Tuple::AttachInstrMemRefRegs(tmp);
                    tmp = s->sym->def;
                }
                ++idx;
                tmp->line = savedLine;
                Tuple::Unlink(tmp);
                Tuple::DetachInstrMemRefRegs(tmp);
                cur = tmp;
                continue;
            }
            AppendSrcInline(cur, s);
            ++idx;
        }
    }

    SymFreeInline(cur->dst->sym->base);
    ReplaceDstInline(cur, cur->dst, origDst);

    if (IsRegOrVar(origDst) && origDst->sym->def) {
        SetDef(origDst->sym, cur);
    } else if (IsMemRef(origDst)) {
        if (HasDef(origDst->src)) {
            OptRebuildSrc(origDst);
            origDst->operandFlags |= 0x40;
        } else if (HasDef(origDst->dst)) {
            OptRebuildSrc(origDst);
            origDst->operandFlags |= 0x40;
        }
    }

    if (otherDst)
        Tuple::AppendDst(cur, otherDst);

    AttachInstrMemRefRegsInline(cur);

    if ((cur->opcode == OPASSIGN || cur->opcode == 0x525 ||
         (cur->opcode && cur->opcode < OPCOUNT && MscIsTupCopy(cur, 1))) &&
        !Tuple::CmpLeafs(cur->src, cur->dst) &&
        !Tuple::QuerySideEffectHelper(cur, 1)) {
        Tuple::Free(cur);
        cur = Tuple::MakeExcept(OPNOP, g_103e8204);
    }

    InsertBeforeInline(tls_8.insertPoint, cur);
    return cur;
}
