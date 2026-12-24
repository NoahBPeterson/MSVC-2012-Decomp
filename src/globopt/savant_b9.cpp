// Constant folding of one instruction of the global optimiser (globopt.obj).
//
// GoptConstantFold folds the arithmetic of an instruction whose sources are
// constants, and the special cases of compares, switches and intrinsics.  It
// shares its helpers and its idioms with the optimiser's OptConstFold
// (src/optimize/constfold.cpp); the declarations below are local because the
// objects that define them keep their own headers.
#include "tuple.h"

struct tagFUNC;

// ---- the structures the functions of this file share ----
struct BvNode;
struct tagBV;
struct tagSBV;
struct tagLOOP;

typedef unsigned __int64 BitWord;

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;      // +0
    BitWord bits;                // +4
    tagSBV *next;                // +0xc
};
#pragma pack(pop)

struct tagBV {
    union {
        tagSBV *head;            // +0
        tagBV *nextFree;
        BvNode *nodes;           // +0, the same nodes in the live-dead pass
    };
    signed char pool;            // +4
    unsigned char pad[3];
};

struct tagARC {
    tagARC *nextOut;            // +0
    tagARC *nextIn;             // +4
    tagBLOCK *source;           // +8
    tagBLOCK *destination;      // +0xc
};

struct tagLOOP {
    unsigned char pad_0[0x10];
    tagBLOCK *blocks;           // +0x10
    tagBLOCK *owner;            // +0x14
};

struct tagBLOCK {
    void *field_0;              // +0
    tagBLOCK *prev;             // +4
    unsigned char pad_8[4];
    tagARC *outgoing;           // +0xc
    unsigned char pad_10[8];
    unsigned long field_18;     // +0x18
    Tuple *marker;              // +0x1c
    Tuple *last;                // +0x20
    tagBV *field_24;            // +0x24
    tagBV *field_28;            // +0x28
    tagBV *field_2c;            // +0x2c
    tagBV *field_30;            // +0x30
    tagBV *field_34;            // +0x34
    tagBV *field_38;            // +0x38
    tagBV *field_3c;            // +0x3c
    tagBV *field_40;            // +0x40
    unsigned char pad_44[0x68];
    tagLOOP *loop;              // +0xac
    unsigned char pad_b0[8];
    int number;                 // +0xb8
};

// The symbol behind a register, temporary or address operand.
struct tagSYM {
    union { void *vtable; char field_0[4]; };            // +00
    union { void *field_4; tagSYM *next; };              // +04
    union {
        unsigned long field_8;                          // +08
        struct { char field_8_lo[2]; unsigned char flags_a; char field_b; };
    };
    union { tagSYM *root; tagSYM *field_c; };            // +0c
    union { tagSYM *nextEquiv; tagSYM *field_10; };      // +10
    int field_14;                                       // +14
    union { Tuple *def; void *field_18; };               // +18
    int field_1c;                                       // +1c
    unsigned long bitIndex;                             // +20
    union { long size; long rangeStart; };               // +24
    union { long offset; long rangeLength; };            // +28
    tagSYM *field_2c;                                   // +2c
    unsigned long field_30;                             // +30
    unsigned char field_34;                             // +34
    char pad_35[3];                                     // +35
    union {
        struct { unsigned char live; unsigned char dead; };
        unsigned short field_38;                        // +38
    };
    unsigned short field_3a;                            // +3a
    char field_3c[3];                                   // +3c
    unsigned char field_3f;                             // +3f
    unsigned char field_40;                             // +40
    char pad_41[0x17];                                  // +41
    void *field_58;                                     // +58
};

// The field at 0x37 as the compare path reads it: it overlaps the packed
// flags above, so it is read through its own view.
struct tagSYMField37 {
    char pad_37[0x37];
    void *field_37;
};

// The thread block: the pool of sparse bit vector nodes at +0x450 and the state
// of the data-flow passes from +0xdd4c. Everything is one array in the original,
// so every access is a displacement from the thread pointer.
struct VectorPools {
    tagSBV *first[47];           // +0x450 in the thread block
    tagSBV *last[47];            // +0x50c
    tagBV *vectors[47];          // +0x5c8
};

struct ThreadBlock {
    unsigned char pad_0[0x450];
    VectorPools pools;           // +0x450
    unsigned char pad_684[0xdd4c - 0x684];
    tagBV *field_dd4c;           // +0xdd4c
    unsigned char pad_dd50[4];
    tagBV *field_dd54;           // +0xdd54
    tagBV *field_dd58;           // +0xdd58
    tagBV *field_dd5c;           // +0xdd5c
    tagBV *field_dd60;           // +0xdd60
    tagBV *field_dd64;           // +0xdd64
    tagBV *field_dd68;           // +0xdd68
    tagBV *field_dd6c;           // +0xdd6c
    unsigned char pad_dd70[4];
    tagBV *field_dd74;           // +0xdd74
    unsigned char pad_dd78[8];
    tagSYM *field_dd80;          // +0xdd80
    unsigned char pad_dd84[1];
    unsigned char field_dd85;    // +0xdd85
    unsigned char pad_dd86[0xca];
    unsigned char field_de50;    // +0xde50
    unsigned char pad_de51[0x10];
    unsigned char field_de61;    // +0xde61
    unsigned char field_de62;    // +0xde62
    unsigned char pad_de63[2];
    unsigned char field_de65;    // +0xde65
    unsigned char pad_de66[0x458e];
    int field_123f4;             // +0x123f4
};

extern __declspec(thread) unsigned char tls_0[0x13000];

// The global optimiser's thread state, as GoptConstantFold sees it.
struct GoptThreadState {
    char field_0[0xde40];
    Tuple *field_de40;                      // +0xde40
    char field_de44[0xde5c - 0xde44];
    unsigned char field_de5c;               // +0xde5c
    char field_de5d[0x1073c - 0xde5d];
    int foldMode;                           // +0x1073c: 1: no folding; 2: only live branches
};
extern const unsigned short *g_10027c08;                // the assertion message
void __fastcall assert(const unsigned short *msg, int line);
void *__fastcall getmem(unsigned pool, unsigned size);

// ---- helpers defined in other objects of the compiler ----
void __fastcall Init(TupleType *type, int base, int size, int align);
unsigned long __fastcall MapOpcode(unsigned long opcode);
void __fastcall GoptRemove(Tuple *t);
void __fastcall GoptUnlinkAndFreeArgs(Tuple *t);
void __fastcall GoptDeleteFlowArc(tagBLOCK *src, tagBLOCK *dst, tagFUNC *func, int flag);
Tuple *__fastcall OptApplyIntArith(Tuple *t, TupleType type, Tuple *operand);
Tuple *__fastcall OptApplyFloatArith(Tuple *t, TupleType type, Tuple *operand);
unsigned char GoptCompareSpecialCase(Tuple *t, __int64 *sa, __int64 *sb, unsigned __int64 *ua,
                                     unsigned __int64 *ub, unsigned char *isUnsigned);
int GoptIntCmpEval(__int64 a, __int64 b, int isUnsigned, unsigned type, unsigned char cc);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long n, long off);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *def);
Tuple *__fastcall GoptConvertConstant(TupleType type, Tuple *t);
Tuple *__fastcall GoptFoldRotate(Tuple *t);
Tuple *__fastcall GoptFoldByteSwap(Tuple *t);
Tuple *__fastcall GoptFoldConstantStrlen(Tuple *t);
Tuple *__fastcall GoptFoldConstantWcslen(Tuple *t);
void __fastcall RemoveSwitch(Tuple *t);
void __fastcall PogoTupCondToUncondBranch(Tuple *t, int flag);
void __fastcall GCSetPtrRefTuple(Tuple *t);
Tuple *__fastcall FindPrev(Tuple *t, unsigned char kind);
Tuple *__fastcall GoptRemoveRedundantCmp(Tuple *a, Tuple *b, Tuple *c, tagBLOCK *blk, tagFUNC *fn, int cond);

// The mask in a local, returned by value, keeps the full-width `and` of the original (docs/codegen.md).
static __forceinline int RegKindMask(Tuple *operand)
{
    int mask = (1 << operand->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// When the operand is a symbol with one definition, `def` is it now.
static __forceinline void SetDefinition(Tuple *dst, Tuple *def)
{
    if (RegKindMask(dst) && dst->sym->def) {
        if (!dst->sym->root->nextEquiv)
            dst->sym->def = def;
        else
            SymSetSyDef(dst->sym, def);
    }
}

static __forceinline int TypeMask(TupleType type, int bits)
{
    int mask = (1 << type.BaseType()) & bits;
    if (!mask)
        return 0;
    return mask;
}

// The tail every folded operand runs into: the old operand goes, the
// instruction becomes an assignment and its constant is converted.
static __forceinline Tuple *FinishFold(Tuple *t, Tuple *folded)
{
    if (folded)
        Tuple::RemoveSrc(t, folded);
    t->opcode = MapOpcode(0x510);
    Tuple *dst = t->dst;
    if (RegKindMask(dst) && dst->sym->def)
        GCSetPtrRefTuple(t);
    t->src->type = t->type;
    if (t->src->kind == 7)
        GoptConvertConstant(t->src->type, t->src);
    return t;
}

static __forceinline Tuple *DropAndReturn(Tuple *t, Tuple *result)
{
    GoptUnlinkAndFreeArgs(t);
    GoptRemove(t);
    return result;
}

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    _ReadWriteBarrier();
    return kind;
}

// The value of a constant operand.
static __forceinline __int64 &ConstantOf(Tuple *t)
{
    return *(__int64 *)&t->field_28;
}

static __forceinline Tuple *FoldCompare(Tuple *t, tagBLOCK *block, tagFUNC *func, __int64 x, __int64 y,
                                        unsigned char isUns);
static __forceinline Tuple *FoldSwitch(Tuple *t, tagBLOCK *block, tagFUNC *func, __int64 x, int isUns);
static __forceinline Tuple *FoldBitTest(Tuple *t, tagBLOCK *block, tagFUNC *func, __int64 x, __int64 y);

#pragma optimize("t", on)
// @ 0x10061140 open 93% regalloc: the steps are the original's, but t and the second operand trade esi and edi. Forcing reg s2524 edi, prio b first and prio a 2 gives both and a the registers of the original; then the frame is still 8 bytes larger (the two halves of x and y share slots with b there) and the folding cases do not all run into one test of the old operand
Tuple *__fastcall GoptConstantFold(Tuple *t, tagBLOCK *block, tagFUNC *func)
{
    for (Tuple *s = t->src; s; s = s->next) {
        if (KindOf(s) == 7 && (s->condition & 0x1f) == 0x1e)
            return t;
    }
    if (t->opcode != 0x550 && t->kind != 0x12 && Tuple::QuerySideEffectHelper(t, 1)) {
        if (t->opcode == 0x577 && KindOf(t->src) == 7) {
            GoptRemove(t);
            return 0;
        }
        return t;
    }
    Tuple *r = OptApplyIntArith(t, t->type, t->src->next);
    if (!r)
        r = OptApplyFloatArith(t, t->type, t->src->next);
    if (r) {
        if (t->src->next)
            Tuple::RemoveSrc(t, t->src->next);
        if (r != t->src)
            Tuple::ReplaceSrc(t, t->src, r);
        t->opcode = MapOpcode(0x510);
        return t;
    }
    if (t->kind == 0x12) {
        int i = t->intrinNum;
        Tuple *result;
        if (i >= 0xd9 && i < 0x32d) {
            // not an intrinsic this function folds
        } else if (i == 0xac || (i >= 0x9f && i == 0xad)) {
            Tuple *p = t->src->sym->def->src;
            Tuple *q = t->src->next->next->sym->def->src;
            if (q->kind == 7 && (q->field_28 | q->field_2c) == 0) {
                Tuple *dst = t->dst;
                result = 0;
                if (dst && dst->kind != KIND_PAS) {
                    result = Tuple::MakeUnary(0x510, t->type, dst, p, Tuple::InsertAfter, t);
                    SetDefinition(result->dst, result);
                }
                return DropAndReturn(t, result);
            }
        } else if (i < 0x9f) {
            // not an intrinsic this function folds
        } else if (i == 0xa7) {
            if (KindOf(t->src->sym->def->src) == 3)
                return GoptFoldConstantStrlen(t);
        } else if (i > 0x349) {
            if (i == 0x34f) {
                if (KindOf(t->src->sym->def->src) == 3)
                    return GoptFoldConstantWcslen(t);
            } else if ((unsigned)(i - 0x5f5) <= 3) {
                result = GoptFoldRotate(t);
                if (result)
                    return DropAndReturn(t, result);
            }
        } else if (i >= 0x347) {
            result = GoptFoldByteSwap(t);
            if (result)
                    return DropAndReturn(t, result);
        } else if (i > 0xd8) {
            if (i <= 0x32e) {
                result = GoptFoldRotate(t);
                if (result)
                    return DropAndReturn(t, result);
            }
        } else if (i == 0xd8) {
            Tuple *c = t->src->sym->def->src;
            if (c->kind == 7 && (c->field_28 | c->field_2c) == 0) {
                Tuple *dst = t->dst;
                result = 0;
                if (dst) {
                    result = Tuple::MakeUnary(0x510, t->type, dst, c, Tuple::InsertAfter, t);
                    SetDefinition(result->dst, result);
                }
                return DropAndReturn(t, result);
            }
        } else if (i <= 0xa0) {
            result = GoptFoldRotate(t);
            if (result)
                    return DropAndReturn(t, result);
        }
    }

    // ---- the main path (0x100611db) ----
    if (!TypeMask(t->type, 0x1e) && t->opcode != 0x53d && t->opcode != 0x514)
        return t;

    Tuple *a = t->src;
    unsigned op = t->opcode;
    Tuple *b = a->next;
    if (op == 0x52c) {
        if (a->kind == 7) {
            Tuple::SwapSrcs(t);
            a = t->src;
            b = a->next;
        }
        if (a->kind == 3 && !(a->sym->flags_a & 0x40) && b->kind == 7
            && (((unsigned short)b->type.bits & 0xfff) <= 4
                || b->field_28 == ConstantOf(b))) {
            unsigned typeBits;
            Init((TupleType *)&typeBits, 6, 0, 0);
            if (a->sym->offset + (long)b->field_28 >= 0) {
                a->sym = SymMakeEquiv(a->sym, *(TupleType *)&typeBits, 0, (long)b->field_28);
                return FinishFold(t, b);
            }
        }
        if (b->kind == 7 && (b->field_28 | b->field_2c) == 0)
            return FinishFold(t, b);
    } else if (op == 0x52e) {
        if (a->kind == 7) {
            Tuple::SwapSrcs(t);
            a = t->src;
            b = a->next;
        }
        if (b->kind == 7) {
            __int64 factor = ConstantOf(b);
            if (factor == 0) {
                Tuple::SwapSrcs(t);
                return FinishFold(t, t->src->next);
            }
            if (factor == 1)
                return FinishFold(t, b);
        }
    } else if (op == 0x510) {
        if (!Tuple::CmpLeafs(t->dst, a)) {
            GoptRemove(t);
            return 0;
        }
    } else if (op == 0x52d) {
        if (!Tuple::CmpLeafs(a, b)) {
            if (a->kind == 3 && b->kind == 3 && a->sym->root == b->sym->root) {
                Tuple *c = Tuple::MakeIntConst(t->type, a->sym->offset - b->sym->offset);
                Tuple::ReplaceSrc(t, a, c);
                return FinishFold(t, b);
            }
        } else {
            Tuple *c = Tuple::MakeIntConst(t->src->type, 0);
            Tuple::ReplaceSrc(t, t->src, c);
            return FinishFold(t, b);
        }
    }

    // ---- the tests that every case falls into ----
    __int64 x;
    __int64 y;
    unsigned char isUns;
    __int64 pair;
    unsigned __int64 first, second;
    unsigned char isUnsigned;
    if (t->opcode == 0x53d && GoptCompareSpecialCase(t, &pair, 0, &first, &second, &isUnsigned)) {
        x = first;
        y = second;
        isUns = isUnsigned;
    } else {
        if (a->kind != 7)
            return t;
        if (b && b->kind != 7)
            return t;
        x = ConstantOf(a);
        y = b ? ConstantOf(b) : 0;
        isUns = (t->type.bits & 0x1f000) == 0x1000;
        unsigned opcode = t->opcode;
        if (opcode < 0x53d)
            return t;
        switch (opcode) {
        case 0x53d:
            break;
        case 0x53e:
            return FoldBitTest(t, block, func, x, y);
        case 0x550:
            return FoldSwitch(t, block, func, x, isUns);
        default:
            return t;
        }
    }
    return FoldCompare(t, block, func, x, y, isUns);
}

static __forceinline Tuple *FoldCompare(Tuple *t, tagBLOCK *block, tagFUNC *func, __int64 x, __int64 y,
                                        unsigned char isUns)
{
    Tuple *operand;
    Tuple *use = Tuple::FindUse(t, &operand);
    if (use->kind == 0x10) {
        unsigned char cc = (unsigned char)use->field_3c;
        unsigned char taken = (unsigned char)GoptIntCmpEval(x, y, isUns, (unsigned short)t->type.bits & 0xfff, cc);
        Tuple *chosen = use->src->next;
        if (!taken)
            chosen = chosen->next;
        Tuple *move = Tuple::MakeUnary(0x510, use->type, use->dst, chosen, Tuple::InsertAfter, use);
        SetDefinition(move->dst, move);
        GoptRemove(t);
        GoptRemove(use);
        ((GoptThreadState *)tls_0)->field_de40 = move->next;
        return move;
    }
    if (!((GoptThreadState *)tls_0)->field_de5c)
        return t;
    unsigned char cc = use->condition & 0x1f;
    unsigned char taken = (unsigned char)GoptIntCmpEval(x, y, isUns, (unsigned short)t->type.bits & 0xfff, cc);
    if (((GoptThreadState *)tls_0)->foldMode)
        PogoTupCondToUncondBranch(use, taken);
    Tuple::RemoveFromCondSetterList(use, t);
    GoptRemove(t);
    tagBLOCK *dead;
    if (taken) {
        dead = (tagBLOCK *)block->field_0;
        use->opcode = MapOpcode(0x547);
        Tuple::RemoveSrc(use, operand);
        use->condition &= 0xe0;
    } else {
        Tuple *label = (Tuple *)((tagSYMField37 *)use->src->sym)->field_37;
        dead = (tagBLOCK *)label->reg;
        if (!dead)
            dead = (tagBLOCK *)FindPrev((Tuple *)((tagSYMField37 *)use->src->sym)->field_37, KIND_BLOCK)->reg;
        if (((GoptThreadState *)tls_0)->field_de40 == use)
            ((GoptThreadState *)tls_0)->field_de40 = use->next;
        GoptRemove(use);
    }
    GoptDeleteFlowArc(block, dead, func, 0);
    return 0;
}

static __forceinline Tuple *FoldSwitch(Tuple *t, tagBLOCK *block, tagFUNC *func, __int64 x, int isUns)
{
    Tuple *kept = 0;
    for (Tuple *s = (Tuple *)t->field_40; s; s = s->next) {
        if (GoptIntCmpEval((int)s->type.bits, x, isUns, (unsigned short)t->type.bits & 0xfff, 5)
            && GoptIntCmpEval(s->field_14, x, isUns, (unsigned short)t->type.bits & 0xfff, 5))
            kept = s;
        else
            GoptDeleteFlowArc(block, (tagBLOCK *)s->prev->reg, func, 0);
    }
    Tuple *target;
    if (kept) {
        target = kept->prev;
        GoptDeleteFlowArc(block, (tagBLOCK *)t->condSetterList->reg, func, 0);
    } else {
        target = t->condSetterList;
    }
    Tuple::MakeBranch(0x547, 0, target, 0, 0, Tuple::InsertAfter, t);
    RemoveSwitch(t);
    return 0;
}

static __forceinline Tuple *FoldBitTest(Tuple *t, tagBLOCK *block, tagFUNC *func, __int64 x, __int64 y)
{
    Tuple *dst = t->dst;
    if (!RegKindMask(dst) || !dst->sym->def)
        return t;
    Tuple *operand;
    Tuple *use = Tuple::FindUse(t, &operand);
    bool cond;
    if ((1 << ((int)y & 0x3f)) & x)
        cond = (use->condition & 0x1f) == 3;
    else
        cond = (use->condition & 0x1f) == 6;
    GoptRemoveRedundantCmp(t, use, operand, block, func, cond);
    return 0;
}

#pragma optimize("", on)

// ---- GdfRemoveDeadStores (globdf.obj, 0x1009ea20) ----

// A leaf operand with the bit number it stands for, at +0x20.
struct OperandBits {
    unsigned char pad_0[0x20];
    unsigned long bit;
};
static __forceinline unsigned long BitOf(Tuple *t)
{
    return ((OperandBits *)t)->bit;
}

enum tagMEMPOOL { MEMPOOL_GLOBAL = 9 };

extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];

tagSBV *__fastcall SbvAlloc(tagBV *bv);
tagSBV *__fastcall SbvAddNode(tagBV *bv, tagSBV *prev);
void __fastcall SbvFreeNode(tagBV *bv, tagSBV *node);
void __fastcall SbvFreeList(tagBV *bv);
void __fastcall SbvFreeRemaining(tagBV *bv, tagSBV *node);
void __fastcall SbvCopy(tagBV *dst, tagBV *src);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall GdfUpdateDeadKillForAliasedSyms();
tagBV *__fastcall GdfCalcUserNonEquivBaseSyms(tagMEMPOOL pool);
tagBLOCK *__fastcall GdfFindStartOfLoop(tagBLOCK *block);
void __fastcall GdfCalcLiveDead(tagBLOCK *first, tagBLOCK *last);
void __fastcall GdfInstrLiveDead(Tuple *t, tagBV *live, tagBV *dead, Tuple **next);
void __fastcall GdfTermGenKillForAvail(unsigned char flag);
void __fastcall GdfKillSymList(tagSYM *sym);
void __fastcall GdfModifyLoopBottomLiveOut(tagBLOCK *block);

// A node from the pool's free list, as the original inlines SbvAlloc.
static __forceinline tagSBV *AllocNode(ThreadBlock *tls, tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = tls->pools.first[pool];
    if (node) {
        tls->pools.first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        tagSBV *end = node + 9;
        tls->pools.first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        tls->pools.last[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}

// The node that holds the bit, or 0 (SbvGetNode, inlined).
static __forceinline tagSBV *GetNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    for (tagSBV *node = bv->head; node; node = node->next)
        if (node->firstBit >= first) {
            if (node->firstBit != first)
                return 0;
            return node;
        }
    return 0;
}

static __forceinline tagSBV *FindOrAddNode(ThreadBlock *tls, tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    node = AllocNode(tls, bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

static __forceinline void SetBitInline(ThreadBlock *tls, tagBV *bv, unsigned long bit)
{
    FindOrAddNode(tls, bv, bit)->bits |= BIT_masks[bit & 63];
}

static __forceinline void ClrBitInline(ThreadBlock *tls, tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetNode(bv, bit);
    if (node) {
        node->bits &= BIT_clear_masks[bit & 63];
        if (!node->bits)
            SbvFreeNode(bv, node);
    }
}

// The bit is added to one set and taken out of another.
static __forceinline void MoveBit(ThreadBlock *tls, tagBV *set, tagBV *clr, unsigned long bit)
{
    SetBitInline(tls, set, bit);
    ClrBitInline(tls, clr, bit);
}

// SbvOr, inlined: merge the sorted words of src into dst.
static __forceinline void OrInline(ThreadBlock *tls, tagBV *dst, tagBV *src)
{
    if (!dst->head) {
        SbvCopy(dst, src);
        return;
    }
    tagSBV **link = &dst->head;
    tagSBV *p = *link;
    tagSBV *s = src->head;
    do {
        if (!s)
            return;
        unsigned long base = s->firstBit;
        if (p->firstBit >= base) {
            if (p->firstBit > base) {
                tagSBV *node = AllocNode(tls, dst);
                node->next = p;
                node->firstBit = base;
                *link = node;
                p = node;
            }
            p->bits |= s->bits;
            s = s->next;
        }
        link = &p->next;
        p = *link;
    } while (p);
    while (s) {
        tagSBV *node = AllocNode(tls, dst);
        node->firstBit = s->firstBit;
        node->bits = s->bits;
        *link = node;
        s = s->next;
        link = &node->next;
    }
}

// SbvAnd, inlined: keep only what both have.
static __forceinline void AndInline(ThreadBlock *tls, tagBV *dst, tagBV *src)
{
    tagSBV **link = &dst->head;
    tagSBV *p = *link;
    tagSBV *s = src->head;
    while (p) {
        if (!s) {
            while (p) {
                tagSBV *next = p->next;
                SbvFreeNode(dst, p);
                p = next;
            }
            *link = 0;
            return;
        }
        if (p->firstBit < s->firstBit) {
            tagSBV *next = p->next;
            SbvFreeNode(dst, p);
            p = next;
            *link = p;
        } else if (p->firstBit > s->firstBit) {
            s = s->next;
        } else {
            p->bits &= s->bits;
            s = s->next;
            if (p->bits) {
                link = &p->next;
                p = *link;
            } else {
                tagSBV *next = p->next;
                SbvFreeNode(dst, p);
                p = next;
                *link = p;
            }
        }
    }
}

// SbvMinus, inlined: take out of dst what src has.
static __forceinline void MinusInline(ThreadBlock *tls, tagBV *dst, tagBV *src)
{
    tagSBV **link = &dst->head;
    tagSBV *p = *link;
    tagSBV *s = src->head;
    while (p && s) {
        if (p->firstBit < s->firstBit) {
            link = &p->next;
            p = *link;
        } else if (p->firstBit > s->firstBit) {
            s = s->next;
        } else {
            p->bits &= ~s->bits;
            s = s->next;
            if (p->bits) {
                link = &p->next;
                p = *link;
            } else {
                tagSBV *next = p->next;
                SbvFreeNode(dst, p);
                p = next;
                *link = p;
            }
        }
    }
}

// SbvFreeList, inlined: splice the chain into the pool's free list.
static __forceinline void ReleaseVector(ThreadBlock *tls, tagBV *bv)
{
    if (bv && bv->head) {
        int pool = bv->pool;
        if (tls->pools.first[pool])
            tls->pools.last[pool]->next = bv->head;
        else
            tls->pools.first[pool] = bv->head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                tls->pools.last[pool] = node;
                break;
            }
        }
        bv->head = 0;
    }
}

// Does `sym` stand for the same bytes as `part`, or more?
static __forceinline bool Covers(tagSYM *sym, tagSYM *part)
{
    return sym->offset <= part->offset && sym->offset + sym->size >= part->offset + part->size;
}

// The marks the previous pass left on the symbols of an operand list.
static __forceinline void ClearOperandMarks(Tuple *leaf)
{
    for (; leaf; leaf = leaf->next) {
        unsigned kind = leaf->kind;
        if ((1u << kind) & 6) {
            tagSYM *sym = leaf->sym;
            if (sym) {
                sym->field_3a &= 0xff9f;
                sym->field_38 = 0;
                leaf->operandFlags &= ~0x4000u;
            }
        } else if (kind == 6) {
            tagSYM *sym = leaf->sym;
            if (sym)
                sym->field_38 = 0;
        }
    }
}

// One leaf whose symbol is split into parts: every part that covers the same
// bytes moves its bit from the "in" set to the "out" set.
static __forceinline void MergeLeafBits(ThreadBlock *tls, Tuple *leaf)
{
    unsigned kind = leaf->kind;
    if ((1u << kind) & 6) {
        tagSYM *sym = leaf->sym;
        if (sym->field_18)
            return;
        for (tagSYM *part = sym->root; part; part = part->next) {
            if (!Covers(sym, part))
                continue;
            unsigned long bit = part->bitIndex;
            MoveBit(tls, tls->field_dd58, tls->field_dd54, bit);
            MoveBit(tls, tls->field_dd60, tls->field_dd5c, bit);
        }
    } else if (kind == 6) {
        tagSYM *sym = leaf->sym;
        if (sym->field_18)
            return;
        for (tagSYM *part = sym->root; part; part = part->next) {
            if (!Covers(sym, part))
                continue;
            MoveBit(tls, tls->field_dd58, tls->field_dd54, part->bitIndex);
        }
    }
}

// One block of a loop: propagate the block's expression records through the
// four work sets of the thread.
static __forceinline void UpdateLoopAvail(ThreadBlock *tls, tagBLOCK *block)
{
    tls->field_dd54 = block->field_24;
    tls->field_dd58 = block->field_28;
    tls->field_dd5c = block->field_34;
    tls->field_dd60 = block->field_38;
    ReleaseVector(tls, tls->field_dd54);
    ReleaseVector(tls, tls->field_dd58);
    ReleaseVector(tls, tls->field_dd5c);
    ReleaseVector(tls, tls->field_dd60);

    if (!block->field_0)
        SbvCopy(block->field_30, tls->field_dd4c);
    OrInline(tls, block->field_30, block->field_2c);
    OrInline(tls, block->field_40, block->field_3c);

    for (Tuple *t = block->last->prev; t != block->marker; t = t->prev) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        if (t->opcode == 0x529)
            continue;
        if (tls->field_de62 && ((unsigned char *)t)[0x25] == 4)
            continue;
        switch (t->kind) {
        case 1:
        case 2:
            continue;
        case 0x12:
            if (!tls->field_de65)
                continue;
            break;
        }
        for (Tuple *leaf = t->dst; leaf; leaf = leaf->next)
            MergeLeafBits(tls, leaf);
        for (Tuple *leaf = t->src; leaf; leaf = leaf->next)
            MergeLeafBits(tls, leaf);
    }
    AndInline(tls, tls->field_dd5c, tls->field_dd74);
    AndInline(tls, tls->field_dd58, block->field_2c);
    MinusInline(tls, tls->field_dd54, block->field_30);
    MinusInline(tls, tls->field_dd60, block->field_40);
    OrInline(tls, block->field_30, tls->field_dd58);
    OrInline(tls, block->field_40, tls->field_dd5c);
    ReleaseVector(tls, block->field_2c);
    ReleaseVector(tls, block->field_30);
    ReleaseVector(tls, block->field_3c);
    ReleaseVector(tls, block->field_40);
}

#pragma optimize("t", on)
// @ 0x1009ea20 open 91% other: zero-store idiom and inferred loop data-flow update
void __fastcall GdfRemoveDeadStores(tagBLOCK *first, tagBLOCK *last)
{
    ThreadBlock *tls = (ThreadBlock *)tls_0;

    if (!last->field_0)
        SbvCopy(last->field_30, tls->field_dd4c);

    // clear the marks the previous pass left on operand symbols
    for (tagBLOCK *b = last; b != first->prev; b = b->prev) {
        for (Tuple *t = b->marker->next; t != b->last; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            if (t->opcode == 0x553) {
                Tuple *use = Tuple::FindUse(t, 0);
                if (use->opcode == 0x510) {
                    tagSYM *sym = use->dst->sym;
                    if (sym && ((1u << use->dst->kind) & 6))
                        GdfKillSymList(sym);
                }
            }
            ClearOperandMarks(t->src);
            ClearOperandMarks(t->dst);
        }
    }

    GdfUpdateDeadKillForAliasedSyms();
    tls->field_dd80 = 0;
    tls->field_dd64 = BvAllocPbv(MEMPOOL_GLOBAL);
    tls->field_dd64->pool = MEMPOOL_GLOBAL;
    tls->field_dd68 = BvAllocPbv(MEMPOOL_GLOBAL);
    tls->field_dd68->pool = MEMPOOL_GLOBAL;
    tls->field_dd6c = BvAllocPbv(MEMPOOL_GLOBAL);
    tls->field_dd6c->pool = MEMPOOL_GLOBAL;
    tls->field_dd74 = GdfCalcUserNonEquivBaseSyms(MEMPOOL_GLOBAL);

    tagBLOCK *stop = first->prev;
    for (tagBLOCK *b = last; b != stop; b = b->prev) {
        tls->field_dd85 = b->loop != 0;
        bool inLoop = false;
        for (tagARC *arc = b->outgoing; arc; arc = arc->nextOut) {
            if (arc->destination->number <= b->number) {
                inLoop = true;
                break;
            }
        }
        if (inLoop) {
            tagBLOCK *start = GdfFindStartOfLoop(b);
            tagLOOP *loop = start->loop;
            if (loop && loop->owner == start && loop->blocks)
                for (tagBLOCK *q = b; q != loop->blocks->prev; q = q->prev)
                    UpdateLoopAvail(tls, q);
            GdfCalcLiveDead(start, last);
            continue;
        }
        if (b->outgoing && !(b->field_18 & 0x200000)) {
            tagBLOCK *to = b->outgoing->destination;
            OrInline(tls, to->field_2c, b->field_30);
            OrInline(tls, to->field_3c, b->field_40);
        }
        OrInline(tls, b->field_30, b->field_2c);
        OrInline(tls, b->field_40, b->field_3c);
        OrInline(tls, tls->field_dd74, b->field_40);

        // the list of dead indirect symbols
        while (tls->field_dd80) {
            tagSYM *sym = tls->field_dd80;
            tls->field_dd80 = sym->field_2c;
            sym->dead = 0;
        }

        // the instructions backwards, removing dead stores
        bool changed = false;
        Tuple *t = b->last->prev;
        while (t != b->marker) {
            if (!(t->flags & TUPLE_IS_INSTR)) {
                t = t->prev;
                continue;
            }
            if (t->kind == 0xc)
                changed = true;
            Tuple *prev = t->prev;
            GdfInstrLiveDead(t, tls->field_dd64, tls->field_dd68, &prev);
            t = prev;
        }
        if (changed) {
            for (Tuple *u = b->marker->next; u; u = u->next) {
                if ((u->flags & TUPLE_IS_INSTR) && u->kind == KIND_BLOCK)
                    break;
            }
            if (tls->field_de61)
                GdfModifyLoopBottomLiveOut(b);
            tls->field_de50 = 1;
        }
    }

    tagBV *bv = tls->field_dd74;
    if (bv) {
        SbvFreeList(bv);
        int pool = bv->pool;
        bv->nextFree = tls->pools.vectors[pool];
        tls->pools.vectors[pool] = bv;
    }
    GdfTermGenKillForAvail(0);
}




// ---- GdfInstrLiveDead (globdf.obj, 0x100a0490) ----


struct BvNode {
    unsigned long base;             // +0   the 64-bit chunk this node describes
    unsigned long lo;               // +4
    unsigned long hi;               // +8
    BvNode *next;                   // +0xc
};



// One element of a PAS: the symbol and the next element.
struct PasNode {
    PasNode *next;                  // +0
    tagSYM *sym;                    // +4
};

struct tagFUNC {
    char field_0[8];
    void *field_8;
    char pad_c[0xe4 - 0xc];
    unsigned long field_e4;         // 0xe4
};

// The per-thread compiler state, read at the offsets the function uses.
struct GdfContext {
    unsigned char pad_0000[0x450];
    BvNode *freeList[0x2f];          // 0x450  free sparse-bit-vector nodes, by pool
    BvNode *freeTail[0x2f];          // 0x50c
    unsigned char pad_05c8[0xdccc - 0x5c8];
    tagFUNC *field_dccc;            // 0xdccc  the function being compiled
    unsigned char pad_dcd0[0xdd2c - 0xdcd0];
    void *field_dd2c;               // 0xdd2c
    unsigned char pad_dd30[0xdd6c - 0xdd30];
    tagBV *field_dd6c;              // 0xdd6c
    unsigned char pad_dd70[0xdd80 - 0xdd70];
    tagSYM *field_dd80;             // 0xdd80  list of symbols made dead
    unsigned char field_dd84;       // 0xdd84
    unsigned char field_dd85;       // 0xdd85
    unsigned char pad_dd86[0xdd90 - 0xdd86];
    tagBV *field_dd90;              // 0xdd90
    unsigned char pad_dd94[0xde04 - 0xdd94];
    unsigned char field_de04;       // 0xde04
    unsigned char pad_de05[0xde44 - 0xde05];
    void *field_de44;               // 0xde44
    unsigned char pad_de48[0xde4c - 0xde48];
    int field_de4c;                 // 0xde4c  recursion depth
    unsigned char pad_de50[0xde62 - 0xde50];
    unsigned char field_de62;       // 0xde62
    unsigned char field_de64;       // 0xde64
    unsigned char pad_de65[0xde66 - 0xde65];
    unsigned char field_de66;       // 0xde66
    unsigned char pad_de67[0xebf0 - 0xde67];
    void **field_ebf0;              // 0xebf0  PAS list, by index
    tagBV **field_ebf4;             // 0xebf4  the bit vector of each PAS
    unsigned char pad_ebf8[0xec1c - 0xebf8];
    void *field_ec1c;               // 0xec1c
    unsigned char pad_ec20[0xec48 - 0xec20];
    unsigned long field_ec48;       // 0xec48  number of PAS in use
    unsigned char pad_ec4c[0xecdc - 0xec4c];
    tagBV *field_ecdc;              // 0xecdc
    unsigned char pad_ece0[0x123f4 - 0xece0];
    int field_123f4;                // 0x123f4
    unsigned char pad_123f8[0x13000 - 0x123f8];
};



extern const unsigned __int64 BIT_masks[];          // 0x100013b0
extern const unsigned __int64 BIT_clear_masks[];    // 0x100011b0




// used by the inlined helpers below; declared in full further down
unsigned char __fastcall GdfIsSymLive(tagSYM *sym, tagBV *live);
unsigned char __fastcall GdfIsSymDead(tagSYM *sym, tagBV *dead);
int __fastcall ItfPasInterf(tagSYM *a, tagSYM *b);
int __fastcall FbvCount(tagBV *bv);
int __fastcall CallSideEffectCardinality(Tuple *t);
void __fastcall GdfZeroGenKillForAvail(void);
void __fastcall GdfUpdateGenKillForAvail(Tuple *t);
void __fastcall GdfKillExpr(tagSYM *sym, Tuple *t);
unsigned char __fastcall QuerySideEffectDst(Tuple *t);
unsigned char __fastcall QuerySideEffectHelper(Tuple *t, unsigned char flag);
Tuple *__fastcall MakeDataAddr(unsigned long op, tagSYM *sym);
Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *oldSrc, Tuple *newSrc);
tagSYM *__fastcall newname(int kind, int a, int b, tagSYM *c);
tagSYM *__fastcall SymMakeUserVar(tagSYM *sym);



// ---- bit vector library ----------------------------------------------------

static __forceinline unsigned long BitMask(unsigned long m)
{
    return ((const unsigned long *)BIT_masks)[m * 2];
}

static __forceinline unsigned long BitMaskHi(unsigned long m)
{
    return ((const unsigned long *)BIT_masks)[m * 2 + 1];
}

static __forceinline unsigned long BitClearMask(unsigned long m)
{
    return ((const unsigned long *)BIT_clear_masks)[m * 2];
}

static __forceinline unsigned long BitClearMaskHi(unsigned long m)
{
    return ((const unsigned long *)BIT_clear_masks)[m * 2 + 1];
}

static __forceinline BvNode *SbvFindNode(tagBV *bv, unsigned long bit)
{
    BvNode *node = bv->nodes;
    unsigned long base = bit & ~0x3fUL;
    while (node && node->base < base)
        node = node->next;
    if (!node || node->base != base)
        return 0;
    return node;
}

static __forceinline unsigned char SbvTestBitInline(tagBV *bv, unsigned long bit)
{
    BvNode *node = SbvFindNode(bv, bit);
    if (!node)
        return 0;
    unsigned long m = bit & 0x3f;
    return ((node->lo & BitMask(m)) | (node->hi & BitMaskHi(m))) != 0;
}

static __forceinline void SbvSetBitInline(tagBV *bv, unsigned long bit)
{
    unsigned long base = bit & ~0x3fUL;
    BvNode **link = &bv->nodes;
    BvNode *node = *link;
    while (node && node->base < base) {
        link = &node->next;
        node = *link;
    }
    if (!node || node->base != base) {
        int pool = bv->pool;
        node = ((GdfContext *)tls_0)->freeList[pool];
        if (node) {
            ((GdfContext *)tls_0)->freeList[pool] = node->next;
        } else {
            BvNode *mem = (BvNode *)getmem(pool, 0xa0);
            ((GdfContext *)tls_0)->freeList[pool] = mem + 1;
            BvNode *end = mem + 9;
            for (BvNode *n = mem + 1; n < end; n++)
                n->next = n + 1;
            end->next = 0;
            ((GdfContext *)tls_0)->freeTail[pool] = end;
            node = mem;
        }
        node->next = 0;
        node->lo = 0;
        node->hi = 0;
        node->base = base;
        node->next = *link;
        *link = node;
    }
    unsigned long m = bit & 0x3f;
    node->lo |= BitMask(m);
    node->hi |= BitMaskHi(m);
}

static __forceinline void SbvClrBitInline(tagBV *bv, unsigned long bit)
{
    BvNode **link = &bv->nodes;
    BvNode *node = *link;
    unsigned long base = bit & ~0x3fUL;
    while (node && node->base < base) {
        link = &node->next;
        node = *link;
    }
    if (!node || node->base != base)
        return;
    unsigned long m = bit & 0x3f;
    node->lo &= BitClearMask(m);
    node->hi &= BitClearMaskHi(m);
    if ((node->lo | node->hi) != 0)
        return;
    *link = node->next;
    int pool = bv->pool;
    node->next = 0;
    if (((GdfContext *)tls_0)->freeList[pool])
        ((GdfContext *)tls_0)->freeTail[pool]->next = node;
    else
        ((GdfContext *)tls_0)->freeList[pool] = node;
    ((GdfContext *)tls_0)->freeTail[pool] = node;
}

// ---- the symbol tests, inlined ---------------------------------------------

static __forceinline unsigned char SymIsLive(tagSYM *sym, tagBV *live)
{
    if (!sym->field_18)
        return SbvTestBitInline(live, sym->bitIndex);
    return sym->live;
}

static __forceinline unsigned char SymIsDead(tagSYM *sym, tagBV *dead)
{
    if (!sym->field_18)
        return SbvTestBitInline(dead, sym->bitIndex);
    return sym->dead;
}

// Do the two live ranges overlap?
static __forceinline int RangesOverlap(tagSYM *a, tagSYM *b)
{
    if (a->rangeStart + a->rangeLength <= b->rangeStart)
        return 0;
    return b->rangeStart + b->rangeLength > a->rangeStart;
}

// Make `sym` live and clear every alias of it from the dead set.
static __forceinline void MarkSymLive(tagSYM *sym, tagBV *live, tagBV *dead)
{
    if (SymIsLive(sym, live))
        return;
    SbvSetBitInline(live, sym->bitIndex);
    for (tagSYM *s = sym->field_c; s; s = s->field_10) {
        if (s == sym)
            continue;
        SbvClrBitInline(dead, s->bitIndex);
    }
}

// The symbols of one PAS: every live one has its aliases cleared from the
// dead set and put on the list of symbols to test for interference.
static __forceinline void ProcessPasSymbols(GdfContext *ctx, PasNode *list, tagBV *bv, tagBV *t2)
{
    for (PasNode *p = list; p; p = p->next) {
        tagSYM *sym = p->sym;
        if (sym->field_8 == 0xc)
            continue;
        if (!SymIsLive(sym, bv))
            continue;
        for (tagSYM *s = sym->field_c; s; s = s->field_10) {
            if (s == sym)
                continue;
            SbvClrBitInline(t2, s->bitIndex);
            if (s->dead)
                continue;
            s->dead = 1;
            s->field_2c = ctx->field_dd80;
            ctx->field_dd80 = s;
        }
    }
}

// Take the symbols just put on the list off again, and keep the ones that
// interfere with the PAS symbol alive.
static __forceinline void PopDeadSymbols(GdfContext *ctx, tagSYM *pasSym)
{
    while (ctx->field_dd80) {
        tagSYM *s = ctx->field_dd80;
        ctx->field_dd80 = s->field_2c;
        if (ItfPasInterf(pasSym, s))
            s->dead = 0;
    }
}

// The available-expression sets of a call: every following instruction that
// writes a symbol kills the expressions it defines.
static __forceinline void UpdateAvailableForCall(Tuple *t)
{
    GdfZeroGenKillForAvail();
    GdfUpdateGenKillForAvail(t);
    for (Tuple *n = t->next; n; n = n->next) {
        if (!(n->flags & 1))
            continue;
        for (Tuple *leaf = n->dst; leaf; leaf = leaf->next) {
            if (!((1 << leaf->kind) & 6))
                continue;
            tagSYM *sym = (tagSYM *)leaf->sym;
            if (!sym)
                continue;
            if (!sym->field_18)
                continue;
            GdfKillExpr(sym, 0);
        }
        GdfUpdateGenKillForAvail(n);
    }
}

// One PAS use of a call: the bit vector of the PAS must describe a single
// symbol, and that symbol (with its aliases) must be dead.
static __forceinline int PasUseIsDead(GdfContext *ctx, Tuple *t, tagSYM *leafSym, tagBV *bv, tagBV *t2)
{
    unsigned long index = (unsigned long)leafSym;
    if (index >= ctx->field_ec48)
        return 0;
    tagBV *set = ctx->field_ebf4[index];
    if (!set)
        return 0;
    PasNode *pas = (PasNode *)ctx->field_ebf0[index];
    if (!pas)
        return 0;
    if (pas->next)
        return 0;
    tagSYM *sym = pas->sym;
    if (sym->field_8 == 0xc)
        return 0;
    if (FbvCount(set) != 1)
        return 0;
    if (CallSideEffectCardinality(t) > 1)
        return 0;
    if (!GdfIsSymDead(sym, bv))
        return 0;
    for (tagSYM *s = sym->field_c; s; s = s->field_10) {
        if (s == sym)
            continue;
        if (GdfIsSymLive(s, bv))
            return 0;
    }
    return 1;
}

// 0x1029f269: the deep chain for an intrinsic call that never returns: the
// operands have to be the exact 0x553/0x50d/0x545 shape, and the range operand
// gets a user variable.  Each step that fails hits an assertion in the original.
static __forceinline void HandleSpecialCall(Tuple *t, Tuple *dst)
{
    if (QuerySideEffectDst(dst))
        return;
    if (t->opcode != 0x553 || t->intrinNum != 0xdf)
        return;
    Tuple *a = t->src;
    if (!((1 << a->kind) & 6) || !a->sym || !((tagSYM *)a->sym)->field_18)
        return;
    Tuple *b = (Tuple *)((tagSYM *)a->sym)->field_18;
    if (b->opcode != 0x50d) {
        assert(g_10027c08, 0xbae);
        return;
    }
    Tuple *c = b->src;
    if (!((1 << c->kind) & 6) || !c->sym || !((tagSYM *)c->sym)->field_18)
        return;
    Tuple *d = (Tuple *)((tagSYM *)c->sym)->field_18;
    if (d->opcode != 0x545) {
        assert(g_10027c08, 0xbb2);
        return;
    }
    if (!QuerySideEffectHelper(d, 1))
        return;
    Tuple *e = d->src;
    if (e->next == 0) {
        assert(g_10027c08, 0xbad);
        return;
    }
    Tuple *f = e->next;
    if (!((1 << f->kind) & 6) || !f->sym || !((tagSYM *)f->sym)->field_18)
        return;
    Tuple *g = (Tuple *)((tagSYM *)f->sym)->field_18;
    if (g->opcode != 0x50d) {
        assert(g_10027c08, 0xbb3);
        return;
    }
    Tuple *h = g->src;
    if (!((1 << h->kind) & 6) || !h->sym || !((tagSYM *)h->sym)->field_18)
        return;
    Tuple *i = (Tuple *)((tagSYM *)h->sym)->field_18;
    if (i->opcode != 0x553) {
        assert(g_10027c08, 0xbb7);
        return;
    }
    if (i->intrinNum != 0xde) {
        assert(g_10027c08, 0xbb8);
        return;
    }
    // 0x1029f3b0: give the range a user variable and use its address.
    Tuple *j = i->src;
    tagSYM *var = (tagSYM *)j->sym;
    tagSYM *inner = (tagSYM *)var->field_18;
    Tuple *range = (Tuple *)inner->field_30;
    tagSYM *name = newname(6, range->field_28, range->field_2c, 0);
    tagSYM *user = SymMakeUserVar(name);
    Tuple *src = b->src;
    ReplaceSrc(b, src, MakeDataAddr(0x4fc, user));
}

// ---- the helpers this function calls ---------------------------------------

int __fastcall CmpLeafs(Tuple *a, Tuple *b);
unsigned char __fastcall QuerySideEffectHelper(Tuple *t, unsigned char flag);
unsigned char __fastcall QuerySideEffectDst(Tuple *t);
void __fastcall SbvFreeNode(tagBV *bv, BvNode *node);
tagSBV *__fastcall SbvAlloc(tagBV *bv);
BvNode *__fastcall SbvGetNode(tagBV *bv, unsigned long bit);
void __fastcall Free(Tuple *t);
void __fastcall FreeList(Tuple *t);
Tuple *__fastcall ReplaceAndUnlinkDst(Tuple *t, Tuple *a, Tuple *b);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, unsigned long type, Tuple *dst, tagSYM *other);
void __fastcall GoptRehashMemRefs(Tuple *t);
void __fastcall HshRemoveFromAssignList(tagSYM *sym);
tagSYM *__fastcall HshEnterAssign(Tuple *t, unsigned char flag);
void __fastcall GdfZeroGenKillForAvail(void);
void __fastcall GdfUpdateGenKillForAvail(Tuple *t);
void __fastcall GdfKillExpr(tagSYM *sym, Tuple *t);
void __fastcall GdfUpdateDeadIndirList(tagSYM *sym, Tuple *t);
unsigned char __fastcall GdfIsSymLive(tagSYM *sym, tagBV *live);
unsigned char __fastcall GdfIsSymDead(tagSYM *sym, tagBV *dead);
void __fastcall GdfSetSymDead(tagSYM *sym, tagBV *bv);
void __fastcall GdfHandleExitGoto(Tuple *t, Tuple *t2);
tagSYM *__fastcall ItfSimplePasIndex(Tuple *t);
int __fastcall ItfPasInterf(tagSYM *a, tagSYM *b);
int __fastcall ItfUseInRange(Tuple *t, Tuple *leaf);
int __fastcall ItfPartialInterf(tagSYM *a, tagSYM *b);
int __fastcall FbvCount(tagBV *bv);
int __fastcall CallSideEffectCardinality(Tuple *t);
void __fastcall QueryCallSideEffect(Tuple *t);
int __fastcall WvmIsMBSpecialOverlap(tagSYM *a, tagSYM *b);
unsigned char __fastcall get_kind(Tuple *t);
unsigned long __fastcall get_opcode(Tuple *t);
tagSYM *__fastcall GetCallFeSym(Tuple *t);
unsigned long __fastcall MapOpcode(unsigned long op);
Tuple *__fastcall MakeExcept(unsigned long op, TupleType type);
Tuple *__fastcall AppendSrc(Tuple *t, Tuple *src);
void __fastcall InsertAfter(Tuple *where, Tuple *t);
void __fastcall RemoveDst(Tuple *t, Tuple *dst);
Tuple *__fastcall MakeReg(unsigned long op, TupleType type, tagSYM *a, tagSYM *b);
Tuple *__fastcall SymMakeTmpReg(TupleType type);
int __fastcall GoptWvmCanCopyPropValue(Tuple *a, Tuple *b, Tuple *c);
Tuple *__fastcall GoptFindPrevTupNoArgPopState(Tuple *t);
void __fastcall GoptRewriteDeadPopState(Tuple *t);
int __fastcall FPMOperationIsAllowed(unsigned long op);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *t);
void __fastcall ChangeToSym(Tuple *t);
Tuple *__fastcall MakeDataAddr(unsigned long op, tagSYM *sym);
Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *oldSrc, Tuple *newSrc);
tagSYM *__fastcall newname(int kind, int a, int b, tagSYM *c);
tagSYM *__fastcall SymMakeUserVar(tagSYM *sym);
Tuple *__fastcall GoptListRemove(Tuple *list, Tuple *t);
unsigned char __fastcall get_ipIsNoReturn(void *ip);


// ---------------------------------------------------------------------------

// A leaf that is a register-like symbol: kind 1 or 2.
static __forceinline int IsSymLeaf(Tuple *t)
{
    return ((1 << t->kind) & 6) != 0;
}

#pragma optimize("t", on)
// @ 0x100a0490 open 66% other: inlined bit-vector helpers and the profile block layout
void __fastcall GdfInstrLiveDead(Tuple *t, tagBV *bv, tagBV *t2, Tuple **out)
{
    GdfContext *ctx = (GdfContext *)tls_0;
    unsigned char *tb = (unsigned char *)t;

    if (tb[0x25] == 1 || tb[0x25] == 2)
        return;
    ctx->field_de4c++;

    int dead = 0;
    Tuple *dst = t->dst;
    if (dst) {
        if (t->opcode == 0x510) {
            // A call: the destination only matters when it has a side effect.
            if (CmpLeafs(dst, t->src) == 0) {
                if (QuerySideEffectHelper(t, 1))
                    dead = 1;
            }
        } else {
            ctx->field_dd84 = 0;
            if (dst->kind == 6) {
                // A register destination whose class needs the memory checks.
                Tuple *src = t->src;
                if (src) {
                    tagSYM *sym = (tagSYM *)dst->sym;
                    if (sym->field_18 && src->kind == 2) {
                        tagSYM *s = sym->field_c;
                        while (s) {
                            if (s == sym)
                                break;
                            if (s->field_8 == 0x58f)
                                break;
                            s = s->field_10;
                        }
                    }
                }
                UpdateAvailableForCall(t);
            } else if (IsSymLeaf(dst)) {
                // Register destination: when the register is dead the instruction dies.
                tagSYM *sym = (tagSYM *)dst->sym;
                if (SymIsDead(sym, bv)) {
                    dead = 1;
                } else {
                    for (tagSYM *s = sym->field_c; s; s = s->field_10) {
                        if (s == sym)
                            continue;
                        if (s->field_18 ? s->live : SbvTestBitInline(bv, s->bitIndex))
                            continue;
                        if (!RangesOverlap(sym, s))
                            continue;
                        SbvClrBitInline(t2, s->bitIndex);
                        SbvSetBitInline(bv, s->bitIndex);
                    }
                }
            } else {
                // 0x100a1066: a memory or other destination leaf.
                unsigned char kind = dst->kind;
                if (kind == 6) {
                    // 0x100a14e6: a type-6 leaf: the register it names must be kept.
                    tagSYM *sym = (tagSYM *)dst->sym;
                    if (sym && sym->field_18 == 0 && !SymIsLive(sym, bv))
                        SbvSetBitInline(bv, sym->bitIndex);
                } else if (kind == 0xb) {
                    if (t->kind == 0x12) {
                        // 0x100a191f: the fourth source operand names a PAS.
                        Tuple *leaf = t->src;
                        if (leaf) {
                            tagSYM *sym = ItfSimplePasIndex(leaf);
                            if (sym) {
                                tagSYM *inner = (tagSYM *)sym->field_18;
                                if (inner && inner->field_8 == 0x524)
                                    ;
                            }
                        }
                    }
                }
                if (t->kind == 0xe && kind == 0xb) {
                    for (Tuple *s = t->src; s; s = s->next) {
                        if (IsSymLeaf(s) && s->sym) {
                            tagSYM *sy = (tagSYM *)s->sym;
                            tagSYM *inner = (tagSYM *)sy->field_18;
                            if (inner && inner->field_8 == 0x524) {
                                // 0x100a1aae
                                GdfUpdateDeadIndirList(sy, t);
                                break;
                            }
                        }
                    }
                }
                Tuple *leaf = t->dst;
                while (leaf) {
                    if (leaf->kind == 0xb) {
                        long index = leaf->field_28;
                        if ((unsigned long)index >= ctx->field_ec48) {
                            assert(g_10027c08, 0xb9a);
                        } else {
                            ProcessPasSymbols(ctx, (PasNode *)ctx->field_ebf0[index], bv, t2);
                            PopDeadSymbols(ctx, (tagSYM *)leaf->sym);
                        }
                    }
                    leaf = leaf->next;
                }
            }
        }

        if (t->opcode == 0x510 && dst->next && dst->next->kind == 2 && t->src &&
            t->src->kind == 2) {
            // 0x100a0a7b: two memory operands of a call: do they interfere?
            Tuple *a = dst->next;
            Tuple *b = t->src;
            if (a->sym && b->sym) {
                tagSYM *x = (tagSYM *)a->sym;
                tagSYM *y = (tagSYM *)b->sym;
                if (x->field_c == y->field_c && RangesOverlap(x, y)) {
                    if (SbvTestBitInline(t2, x->bitIndex) || SbvTestBitInline(bv, y->bitIndex)) {
                        dead = 1;
                    } else if (ItfPartialInterf(x, y)) {
                        dead = 1;
                    }
                }
            }
        }

        // Walk the destination list.
        for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
            if (leaf->kind <= 2) {
                tagSYM *sym = (tagSYM *)leaf->sym;
                if (!SymIsLive(sym, bv))
                    continue;
                if (!sym->field_18) {
                    for (tagSYM *s = sym->field_c; s; s = s->field_10) {
                        if (s == sym)
                            continue;
                        if (!RangesOverlap(sym, s))
                            continue;
                        s->live = 0;
                        s->dead = 1;
                        SbvClrBitInline(t2, s->bitIndex);
                    }
                } else {
                    for (tagSYM *s = sym->field_c; s; s = s->field_10) {
                        if (!RangesOverlap(sym, s))
                            continue;
                        // 0x100a08b0: clear the dead bit of an overlapping alias
                        SbvClrBitInline(t2, s->bitIndex);
                        SbvSetBitInline(bv, s->bitIndex);
                    }
                }
                if (ctx->field_dd80) {
                    for (tagSYM *s = ctx->field_dd80; s; s = s->field_2c) {
                        if (ItfPasInterf(s, sym))
                            s->dead = 0;
                    }
                }
            } else {
                // 0x100a0fc6: an intrinsic operand.
                if (get_kind(leaf) == 0x12) {
                    unsigned short n = leaf->intrinNum;
                    if (n == 0xad || n == 0xac) {
                        tagSYM *sym = ItfSimplePasIndex((Tuple *)leaf->sym);
                        if (sym) {
                            Tuple *x = t->src;
                            if (x && x->sym && ((tagSYM *)x->sym)->field_c == sym &&
                                sym->field_c && ((tagSYM *)sym->field_c)->field_8 == 7 &&
                                ((tagSYM *)sym->field_c)->rangeStart == ((tagSYM *)x->sym)->rangeStart) {
                                GdfSetSymDead(sym, t2);
                            }
                        }
                    }
                }
            }
        }

        // 0x1029f252: a register destination whose symbol is a definition.
        for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
            if (!IsSymLeaf(leaf) || !leaf->sym)
                continue;
            tagSYM *sym = (tagSYM *)leaf->sym;
            if (sym->field_8 != 3)
                continue;
            if (sym->field_c->field_10 == 0)
                sym->field_18 = 0;
            else
                SymSetSyDef(sym, 0);
            if (leaf->kind == 1)
                ChangeToSym(leaf);
        }

        // 0x100a0c7f: keep the assignment hash in step with the rewritten operand.
        if (dst->sym) {
            tagSYM *sym = (tagSYM *)dst->sym;
            if (sym->field_2c == 0 && t->field_2c == 0) {
                if (IsSymLeaf(dst))
                    HshRemoveFromAssignList(sym);
                HshEnterAssign(t, 1);
            } else {
                GoptRehashMemRefs(t);
            }
        }

        // 0x100a1489: a call whose destination is a register: the register
        // stays alive as long as the callee can still be reached.
        if (t->opcode == 0x510 && IsSymLeaf(dst)) {
            tagSYM *base = (tagSYM *)dst->sym;
            tagSYM *sym = base->field_c;
            if (sym && sym->next) {
                sym = sym->next;
                if (sym->field_34 == 1 && ((sym->field_3f >> 1) & 7) == 1 &&
                    sym->next == 0 && ((sym->field_40 >> 1) & 1) &&
                    get_ipIsNoReturn((char *)sym->field_58 + 0x50)) {
                    unsigned char kind = get_kind(t);
                    if (kind == 0xe || kind == 0x12) {
                        if (get_opcode(t) == 0x555)
                            t->opcode = MapOpcode(0x52d);
                        HandleSpecialCall(t, dst);
                    } else if (kind != 0x15) {
                        if (!QuerySideEffectDst(dst)) {
                            tagSYM *fe = GetCallFeSym(t);
                            if (fe) {
                                QueryCallSideEffect(t);
                            } else if (ctx->field_dd2c || sym->field_34) {
                                dead = 1;
                            }
                        }
                    }
                }
            }
        }
    } else {
        // No destination: a block end, a label, a pop state...
        if (t->opcode == 0x577) {
            if ((tb[0x25] & 1) || t->kind == 0x11) {
                // 0x100a0d2e: scan on for the end of the range
                for (Tuple *s = t->next; s; s = s->next) {
                    unsigned char *sb = (unsigned char *)s;
                    if (sb[0x25] == 1 || sb[0x25] == 2 || sb[0x25] == 0x12)
                        break;
                    if (s->kind == 0x14) {
                        if (get_kind(s) == 0x12 && s->intrinNum == 0x524)
                            break;
                        continue;
                    }
                    if (s->opcode == 0x5a0 || (s->flags & 1))
                        break;
                    if (s->kind == 0x1a)
                        break;
                }
            }
        }
    }

    // The source operands.
    Tuple *src = t->src;
    if (!src)
        return;
    do {
        switch (src->kind) {
        case 0:
        case 1: {
            // A symbol use: make it live, and clear it from the dead set.
            tagSYM *sym = (tagSYM *)src->sym;
            if (!SymIsLive(sym, bv)) {
                src->field_14 |= 0x4000;
                MarkSymLive(sym, bv, t2);
            }
            break;
        }
        case 2:
        case 3:
        case 4:
        case 6:
        case 7:
        case 8:
            break;
        case 5: {
            // A memory operand: its PAS decides what may be dead.
            long index = src->field_28;
            if ((unsigned long)index >= ctx->field_ec48) {
                assert(g_10027c08, 0xb9a);
                break;
            }
            ProcessPasSymbols(ctx, (PasNode *)ctx->field_ebf0[index], bv, t2);
            PopDeadSymbols(ctx, (tagSYM *)src->sym);
            if (PasUseIsDead(ctx, t, (tagSYM *)src->sym, bv, t2)) {
                // The destination list is not used at all: drop it.
                if (t->dst) {
                    FreeList(t->dst);
                    t->dst = 0;
                }
                dead = 1;
            }
            break;
        }
        case 9:
            break;
        case 10:
        case 11: {
            // A PAS use of a call: only a single-symbol PAS is handled.
            if (PasUseIsDead(ctx, t, (tagSYM *)src->sym, bv, t2)) {
                if (t->dst) {
                    FreeList(t->dst);
                    t->dst = 0;
                }
                dead = 1;
            }
            break;
        }
        }
    } while ((src = src->next) != 0);

    // 0x100a13ec: the instruction had no observable side effect, so it goes.
    if (dead || !QuerySideEffectHelper(t, 1)) {
        if (ctx->field_de04) {
            for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
                if (IsSymLeaf(leaf) && leaf->sym) {
                    tagSYM *sym = (tagSYM *)leaf->sym;
                    SbvGetNode(ctx->field_dd90, sym->bitIndex);
                }
            }
        }
        if (ctx->field_dd85)
            ctx->field_de66 = 1;
        ctx->field_de64 = 1;
        if ((ctx->field_dccc->field_e4 & 0x200000) && t->kind == 0x12 && t->intrinNum == 0xba4) {
            *out = GoptFindPrevTupNoArgPopState(t);
            GoptRewriteDeadPopState(t);
        }
        if (ctx->field_de44) {
            Tuple *rest = GoptListRemove((Tuple *)ctx->field_de44, t);
            ctx->field_de44 = GoptListRemove(rest, t);
        }
        t->prev->next = t->next;
        t->next->prev = t->prev;
        Free(t);
    }
}
