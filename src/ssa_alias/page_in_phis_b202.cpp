// build: ltcg /O2
// SsaGoptPageInPhis (ssa_alias.obj): the phis at the start of a block, for the names that wait there.
#include <intrin.h>
#pragma intrinsic(_BitScanForward)

typedef unsigned __int64 BitWord;
enum SSACLASS { SSACLASS_ONE = 1, SSACLASS_TWO = 2, SSACLASS_THREE = 3 };
enum tagMEMPOOL { MP_HEAP = 0, MP_17 = 0x17, MP_OP = 0x1b };
enum { OP_PHI = 0x529 };

struct tagBLOCK;
struct tagSYM {
    int field_0[2];
    unsigned char kind;                                 // 0x08, 1: a register
    unsigned char field_9;
    unsigned char gcFlags;                              // 0x0a, 0x40: holds a pointer the collector knows
};
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;                                        // 0x04
    unsigned long opcode;                               // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d, 1: an instruction, 0x80: a pointer the collector knows
    unsigned char allocationFlags;                      // 0x0e, 1: from the heap
    unsigned char condition;                            // 0x0f
    TupleType type;                                     // 0x10
    unsigned field_14;                                  // 0x14
    Tuple *prev;                                        // 0x18, of an operand: its definition
    union { unsigned operandFlags; unsigned char operandFlagsLow; };    // 0x1c
    unsigned field_20;                                  // 0x20
    union { tagSYM *sym; unsigned char useless; };      // 0x24
    tagSYM *reg;                                        // 0x28
    tagBLOCK *phiBlock;                                 // 0x2c
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34

    __forceinline Tuple(unsigned char k) : kind(k) {}
    void set_isGcPtrRef(unsigned char value);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *UseLeaf(Tuple *);
    static void AppendSrcMemRefRegs(Tuple *, Tuple *);
    static Tuple *GetListTail(Tuple *);
    static Tuple *GetListTailBeforeVolatilePas(Tuple *);
};
class OpTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    unsigned field_38, field_3c;
    __forceinline OpTuple() : Tuple(12) {}
};

struct tagARC {
    tagARC *nextOut;                                    // 0x00
    tagARC *nextIn;                                     // 0x04
};
struct tagBV {
    void *head;                                         // 0x00
    unsigned char pool;                                 // 0x04
};
struct tagBLOCK {
    tagBLOCK *next;                                     // 0x00
    tagBLOCK *prev;                                     // 0x04
    tagARC *incoming;                                   // 0x08
    int field_c[3];                                     // 0x0c
    int flags;                                          // 0x18, 2: has phis
    Tuple *first;                                       // 0x1c
    Tuple *last;                                        // 0x20
    int field_24[24];                                   // 0x24
    tagBV *phisThree;                                   // 0x84, the names that need a phi here
    tagBV *phisOne;                                     // 0x88
    tagBV *constPhisOne;                                // 0x8c, those that are constants
    tagBV *phisTwo;                                     // 0x90
};
struct tagOPTRENAME {
    int state;                                          // 0x00, 3: killed
    tagBLOCK *block;                                    // 0x04
    Tuple *def;                                         // 0x08
};

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;                             // 0x00
    BitWord bits;                                       // 0x04
    tagSBV *next;                                       // 0x0c
};
struct tagSBVNEXTPOS {
    tagSBV *node;                                       // 0x00
    BitWord bits;                                       // 0x04, not visited yet
};
#pragma pack(pop)

// The thread state from offset 0x100, where this file's own link puts it (docs/codegen.md, "Thread-local state").
struct ThreadState {
    char field_100[0x7fc - 0x100];
    Tuple *freeTuples;                                  // 0x7fc, recycled tuples
    char field_800[0x11460 - 0x800];
    tagOPTRENAME **renamesOne;                          // 0x11460, the rename stacks of the three classes,
    tagOPTRENAME **renamesThree;                        // 0x11464
    tagOPTRENAME **renamesTwo;                          // 0x11468
    char field_1146c[0xc];
    tagBV *activeOne;                                   // 0x11478, and which of them are in use
    tagBV *activeTwo;                                   // 0x1147c
};
extern __declspec(thread) ThreadState tls_100;
extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];

tagBV *BvAllocPbv(tagMEMPOOL pool);
tagSBV *SbvGetOrAddNode(tagBV *bv, unsigned long bit);
unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
void SbvSetBit(tagBV *bv, unsigned long bit);
Tuple *SsaOptMakeSimplePhiNode(Tuple *def, tagBLOCK *block);
void SsaOptPutPhiInTupleStream(Tuple *phi, tagBLOCK *block, SSACLASS cls);
char *getmem(unsigned pool, unsigned size);
extern "C" void *__cdecl memset(void *, int, unsigned);

// ---- a new tuple ----

static __forceinline OpTuple *AllocateOpTuple(tagMEMPOOL pool)
{
    Tuple *p = tls_100.freeTuples;
    if (p) {
        tls_100.freeTuples = p->next;
        memset(p, 0, sizeof(OpTuple));
    } else {
        p = (Tuple *)getmem(pool, sizeof(OpTuple));
    }
    __assume(p != 0);
    p->condition |= 0x80;
    if (pool == MP_HEAP)
        p->allocationFlags |= 1;
    else
        p->allocationFlags &= ~1;
    // The constructor is called by name: a placement `new` tests the pointer again, and that branch spoils the profile.
    OpTuple *t = (OpTuple *)p;
    t->OpTuple::OpTuple();
    return t;
}

static __forceinline Tuple *MakePhi(TupleType type)
{
    OpTuple *t = AllocateOpTuple(MP_OP);
    t->flags |= 1;
    t->opcode = OP_PHI;
    t->type = type;
    t->src = t->dst = 0;
    return t;
}

// ---- appending an operand ----

// The mask is kept in a local for the original's `and` (docs/codegen.md).
static __forceinline int IsKind(Tuple *t, int kinds)
{
    int mask = (1 << t->kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

// Operands behind the real ones: registers of a memory reference and sets of symbols.
static __forceinline bool IsAuxiliary(Tuple *t)
{
    return IsKind(t, 0xffe) && ((t->operandFlagsLow & 0x80) || t->kind == 0xb || t->kind == 0xa);
}

// `List`: the operands meant, Tuple::src or Tuple::dst. Each of the two lists has its own copies of these functions.
template<Tuple *Tuple::*List> static __forceinline Tuple *LastRealOperand(Tuple *t)
{
    if (t && IsAuxiliary(t))
        return 0;
    Tuple *next;
    for (; t; t = next) {
        next = t->next;
        if (!next || IsAuxiliary(next))
            return t;
    }
    return 0;
}

// The operand of `list` that `leaf` goes behind, 0: the front.
template<Tuple *Tuple::*List> static __forceinline Tuple *FindPlace(Tuple *t, Tuple *leaf, Tuple *list)
{
    if (IsAuxiliary(leaf)) {
        if (t->kind == 0xe && !(leaf->kind == 0xb && (leaf->operandFlags & 0x100)))
            return Tuple::GetListTailBeforeVolatilePas(list);
        return Tuple::GetListTail(list);
    }
    if (t->kind == 0xe && leaf->kind == 1 && leaf->reg && leaf->reg->kind == 1)
        return Tuple::GetListTailBeforeVolatilePas(list);
    return LastRealOperand<List>(list);
}

template<Tuple *Tuple::*List> static __forceinline void LinkRest(Tuple *leaf, Tuple *rest)
{
    if (rest) {
        while (Tuple *next = leaf->next)
            leaf = next;
        leaf->next = rest;
    }
}

// Links the operand into its list; returns what has to follow it.
template<Tuple *Tuple::*List> static __forceinline Tuple *LinkOperand(Tuple *t, Tuple *leaf)
{
    Tuple *rest = t->*List;
    Tuple *place = FindPlace<List>(t, leaf, rest);
    if (place) {
        rest = place->next;
        place->next = leaf;
    } else
        t->*List = leaf;
    if (IsKind(leaf, 0x60) && !(leaf->operandFlags & 0x8000))
        Tuple::AppendSrcMemRefRegs(t, leaf);
    return rest;
}

static __forceinline void AppendSrc(Tuple *t, Tuple *leaf)
{
    if (IsKind(leaf, 0xffe))
        leaf = Tuple::UseLeaf(leaf);
    Tuple *rest = LinkOperand<&Tuple::src>(t, leaf);
    LinkRest<&Tuple::src>(leaf, rest);
}

static __forceinline bool HoldsGcPointer(Tuple *t)
{
    return IsKind(t, 6) && (t->sym->gcFlags & 0x40);
}

// Marks a move whose operand is a pointer the collector knows.
static __forceinline void PropagateGcFlags(Tuple *t)
{
    // The original's profile puts a test for the opcodes around OP_PHI, which are no moves, in front of the switch.
    if (t->opcode >= 0x513 && t->opcode < 0x53d)
        return;
    switch (t->opcode) {
    case 0x32:
    case 0x53d:
        if (HoldsGcPointer(t->src))
            t->set_isGcPtrRef(1);
        break;
    case 0x510:
    case 0x512:
        if (HoldsGcPointer(t->src))
            t->set_isGcPtrRef(1);
        if (t->src->flags & 0x80)
            t->set_isGcPtrRef(1);
        // fall through
    case 0x545:
    case 0x553:
        if (IsKind(t->dst, 6)) {
            if (t->flags & 0x80)
                t->dst->sym->gcFlags |= 0x40;
            if (t->dst->sym->gcFlags & 0x40)
                t->set_isGcPtrRef(1);
        }
        break;
    }
}

static __forceinline void AppendDst(Tuple *t, Tuple *leaf)
{
    leaf = Tuple::UseLeaf(leaf);
    Tuple *rest = LinkOperand<&Tuple::dst>(t, leaf);
    PropagateGcFlags(t);
    LinkRest<&Tuple::dst>(leaf, rest);
}

// ---- the phis of a block ----

static __forceinline Tuple *CopyOperand(Tuple *def)
{
    Tuple *copy = Tuple::Copy(def, MP_OP);
    copy->field_14 = 0;
    copy->prev = 0;
    return copy;
}

// SsaOptMakeSimplePhiNode (0x10112650), inlined.
static __forceinline Tuple *MakeSimplePhi(Tuple *def, tagBLOCK *block)
{
    Tuple *phi = MakePhi(def->type);
    phi->phiBlock = block;
    phi->useless = 0;
    phi->field_14 = 0;
    for (tagARC *arc = block->incoming; arc; arc = arc->nextIn)
        AppendSrc(phi, CopyOperand(def));
    AppendDst(phi, CopyOperand(def));
    return phi;
}

// SsaOptPutPhiInTupleStream (0x101115e0), inlined.
static __forceinline void PutPhi(Tuple *phi, tagBLOCK *block)
{
    Tuple *where = block->first;
    while ((where->kind == 0x19 || where->kind == 0x1a) && where != block->last)
        where = where->next;
    phi->prev = where->prev;
    where->prev = phi;
    phi->next = where;
    phi->prev->next = phi;
    block->flags |= 2;
    phi->field_14 = 0;
}

// SbvNextEx (0x100d8c80) for the next bit, inlined, with the cursor in locals.
static __forceinline unsigned long NextBitOf(tagSBV *&node, BitWord &bits)
{
    if (!bits) {
        if (!node)
            return ~0UL;
        node = node->next;
        if (!node)
            return ~0UL;
        bits = node->bits;
    }
    unsigned long low = (unsigned long)bits;
    unsigned long word, base;
    if (low) {
        word = low;
        base = 0;
    } else {
        word = (unsigned long)(bits >> 32);
        base = 32;
    }
    unsigned long offset;
    if (!_BitScanForward(&offset, word))
        return ~0UL;
    unsigned long pos = offset + base;
    __assume(pos < 64);                                 // keeps the sum apart from the next one
    unsigned long bit = node->firstBit + pos;
    bits &= BIT_clear_masks[bit & 63];
    return bit;
}

// The assertion keeps the jumps of `return -1` from being threaded through the caller's test.
static __forceinline unsigned long NextBit(tagSBV *&node, BitWord &bits)
{
    unsigned long bit = NextBitOf(node, bits);
    __assume(bit == ~0UL || node != 0);
    return bit;
}

static __forceinline bool IsLive(tagOPTRENAME *ren)
{
    return ren && ren->state != 3;
}

// The body stands here so that the link sees that the second argument is not read.
__declspec(noinline) void SsaOptInstantiateHshNoPhi(tagBLOCK *block, tagBLOCK *, tagOPTRENAME *rename, SSACLASS cls)
{
    SsaOptPutPhiInTupleStream(SsaOptMakeSimplePhiNode(rename->def, block), block, cls);
}

static __forceinline tagBV *NewSet()
{
    tagBV *bv = BvAllocPbv(MP_17);
    bv->pool = MP_17;
    return bv;
}

// @ 0x100da750 open 94% regalloc: built for speed, as the original is; left are the block order and the registers of place, leaf and block, four more copies of -1 than in the original, and 4 bytes of stack; the guessed profile entry=1000 fill brings it closer, fit and a register search with it did not finish it
void SsaGoptPageInPhis(tagBLOCK *block, tagBLOCK *from, SSACLASS cls)
{
    tagSBVNEXTPOS pos;
    if (!block->incoming->nextIn)
        return;
    if (cls == SSACLASS_THREE) {
        if (!block->phisThree)
            return;
        unsigned long i = SbvNextEx(block->phisThree, &pos);
        if (i == ~0UL)
            return;
        BitWord bits = pos.bits;
        tagSBV *node = pos.node;
        for (; i != ~0UL; i = NextBit(node, bits)) {
            tagOPTRENAME *ren = tls_100.renamesThree[i];
            if (ren)
                PutPhi(MakeSimplePhi(ren->def, block), block);
        }
    } else if (cls == SSACLASS_ONE) {
        if (!block->phisOne)
            block->phisOne = NewSet();
        if (!block->constPhisOne)
            block->constPhisOne = NewSet();
        unsigned long i = SbvNextEx(tls_100.activeOne, &pos);
        if (i != ~0UL) {
            BitWord bits = pos.bits;
            tagSBV *node = pos.node;
            for (; i != ~0UL; i = NextBit(node, bits)) {
                tagOPTRENAME *ren = tls_100.renamesOne[i];
                if (IsLive(ren)) {
                    tagBV *bv;
                    unsigned char kind = ren->def->kind;
                    if (kind == 2)
                        bv = block->constPhisOne;
                    else
                        bv = block->phisOne;
                    tagSBV *found = SbvGetOrAddNode(bv, i);
                    found->bits |= BIT_masks[i & 63];
                }
            }
        }
        if (block->phisOne) {
            for (unsigned long i = SbvNextEx(block->phisOne, &pos); i != ~0UL; i = SbvNextEx(0, &pos)) {
                tagOPTRENAME *ren = tls_100.renamesOne[i];
                if (IsLive(ren) && (ren->def->kind == 7 || ren->def->kind == 6))
                    SsaOptInstantiateHshNoPhi(block, from, ren, SSACLASS_ONE);
            }
        }
        if (block->constPhisOne) {
            for (unsigned long i = SbvNextEx(block->constPhisOne, &pos); i != ~0UL; i = SbvNextEx(0, &pos)) {
                tagOPTRENAME *ren = tls_100.renamesOne[i];
                if (IsLive(ren) && ren->def->kind != 6 && ren->def->kind != 7)
                    SsaOptPutPhiInTupleStream(SsaOptMakeSimplePhiNode(ren->def, block), block, SSACLASS_ONE);
            }
        }
    } else {
        if (!block->phisTwo)
            block->phisTwo = NewSet();
        for (unsigned long i = SbvNextEx(tls_100.activeTwo, &pos); i != ~0UL; i = SbvNextEx(0, &pos)) {
            if (IsLive(tls_100.renamesTwo[i]))
                SbvSetBit(block->phisTwo, i);
        }
        if (block->phisTwo) {
            for (unsigned long i = SbvNextEx(block->phisTwo, &pos); i != ~0UL; i = SbvNextEx(0, &pos)) {
                tagOPTRENAME *ren = tls_100.renamesTwo[i];
                if (IsLive(ren))
                    SsaOptInstantiateHshNoPhi(block, from, ren, cls);
            }
        }
    }
}
