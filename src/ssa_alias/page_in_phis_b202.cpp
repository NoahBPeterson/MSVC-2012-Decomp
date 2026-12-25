// build: ltcg /O2
// SsaGoptPageInPhis (ssa_alias.obj): the phis at the start of a block, for the names that wait there.
#include <intrin.h>
#pragma intrinsic(_BitScanForward)
#include "accessors.h"

CHECKED_READ(src)
CHECKED_READ(dst)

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

// ---- a new tuple: Tuple::MakePhi (0x101126b0), in line here ----

__forceinline void *operator new(unsigned, void *p) { return p; }

static __forceinline OpTuple *AllocateOpTuple(tagMEMPOOL pool)
{
    Tuple *p = tls_100.freeTuples;
    if (p) {
        tls_100.freeTuples = p->next;
        memset(p, 0, sizeof(OpTuple));
    } else {
        p = (Tuple *)getmem(pool, sizeof(OpTuple));
        p->condition |= 0x80;
    }
    if (pool == MP_HEAP)
        p->allocationFlags |= 1;
    else
        p->allocationFlags &= ~1;
    OpTuple *t = ::new(p) OpTuple;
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

// `N` in the templates below numbers the places where a helper stands in line: each copy has its own counts in the profile.

template<class T> static __forceinline unsigned char KindOf(T *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// Whether the kind is one of a set, as the mask itself: returned this way, c2 keeps the full-width `and` (docs/codegen.md).
static __forceinline int KindMask(unsigned kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

// Operands behind the real ones: registers of a memory reference and sets of symbols.
template<int N> static __forceinline bool IsAuxiliary(Tuple *t)
{
    return (KindMask(t->kind, 0xffe) && (t->operandFlags & 0x80)) || t->kind == 0xb || t->kind == 0xa;
}

// The loop stands in a helper of its own: its end then sets the null result again, as in the original.
template<int N> static __forceinline Tuple *LastBeforeAuxiliary(Tuple *list)
{
    while (list) {
        Tuple *following = list->next;
        if (following && !IsAuxiliary<2 + 2 * N>(following))
            list = list->next;
        else
            return list;
    }
    return 0;
}

// Tuple::GetListTailBeforeAuxiliaries, in line here.
template<int N> static __forceinline Tuple *TailBeforeAuxiliaries(Tuple *list)
{
    if (list) {
        if (!IsAuxiliary<1 + 3 * N>(list))
            return LastBeforeAuxiliary<N>(list);
    }
    return 0;
}

// The operand of `list` that `leaf` goes behind, 0: the front.
template<int N> static __forceinline Tuple *FindPlace(Tuple *t, Tuple *leaf, Tuple *list)
{
    if ((KindMask(leaf->kind, 0xffe) && (leaf->operandFlags & 0x80)) || leaf->kind == 0xb || leaf->kind == 0xa) {
        if (t->kind == 0xe && (leaf->kind != 0xb || !(leaf->operandFlags & 0x100)))
            return Tuple::GetListTailBeforeVolatilePas(list);
        return Tuple::GetListTail(list);
    }
    if (t->kind == 0xe && KindOf(leaf) == 1 && leaf->reg && leaf->reg->kind == KindOf(leaf))
        return Tuple::GetListTailBeforeVolatilePas(list);
    return TailBeforeAuxiliaries<N>(list);
}

// Tuple::AppendSrc (0x100bebc0), in line here.
static __forceinline void AppendSrc(Tuple *t, Tuple *src)
{
    Tuple *leaf = KindMask(src->kind, 0xffe) ? Tuple::UseLeaf(src) : src;
    Tuple *rest = t->src;
    Tuple *after = FindPlace<0>(t, leaf, rest);
    if (after) {
        rest = after->next;
        after->next = leaf;
    } else {
        t->src = leaf;
    }
    if (KindMask(leaf->kind, 0x60) && !(leaf->operandFlags & 0x8000))
        Tuple::AppendSrcMemRefRegs(t, leaf);
    if (rest) {
        Tuple *next;
        while ((next = leaf->next) != 0)
            leaf = next;
        leaf->next = rest;
    }
}

// Tuple::AppendDst (0x100bfc70), in line here.
static __forceinline void AppendDst(Tuple *t, Tuple *dst)
{
    Tuple *leaf = Tuple::UseLeaf(dst);
    Tuple *rest = t->dst;
    Tuple *after = FindPlace<1>(t, leaf, rest);
    if (after) {
        rest = after->next;
        after->next = leaf;
    } else {
        t->dst = leaf;
    }
    if (KindMask(leaf->kind, 0x60) && !(leaf->operandFlags & 0x8000))
        Tuple::AppendSrcMemRefRegs(t, leaf);
    // GCSetPtrRefTuple, in line here.
    switch (t->opcode) {
    case 0x32:
    case 0x53d:
        if (KindMask(KindOf(Read_src(t)), 6) && (Read_src(t)->sym->gcFlags & 0x40))
            t->set_isGcPtrRef(1);
        break;
    case 0x510:
    case 0x512:
        if (KindMask(KindOf(Read_src(t)), 6) && (Read_src(t)->sym->gcFlags & 0x40))
            t->set_isGcPtrRef(1);
        if (Read_src(t)->flags & 0x80)
            t->set_isGcPtrRef(1);
        // Fall through to propagate the reference to the destination.
    case 0x545:
    case 0x553:
        if (KindMask(KindOf(Read_dst(t)), 6)) {
            if (t->flags & 0x80)
                Read_dst(t)->sym->gcFlags |= 0x40;
            if (Read_dst(t)->sym->gcFlags & 0x40)
                t->set_isGcPtrRef(1);
        }
    }
    if (rest) {
        Tuple *next;
        while ((next = leaf->next) != 0)
            leaf = next;
        leaf->next = rest;
    }
}

// ---- the phis of a block ----

static __forceinline Tuple *CopyOperand(Tuple *def)
{
    Tuple *copy = Tuple::Copy(def, MP_OP);
    copy->field_14 = 0;
    copy->prev = 0;
    return copy;
}

// SsaOptMakeSimplePhiNode (0x10112650), in line here.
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

// SsaOptPutPhiInTupleStream (0x101115e0), in line here.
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

// The next node of the set, and its bits; false behind the last one.
template<int N> static __forceinline bool Advance(tagSBV *&node, BitWord &bits)
{
    if (!node)
        return false;
    node = node->next;
    if (!node)
        return false;
    bits = node->bits;
    return true;
}

// SbvNextEx (0x100d8c80) for the next bit, in line here, with the cursor in locals.
template<int N> static __forceinline unsigned long FindNextBit(tagSBV *&node, BitWord &bits)
{
    if (bits || Advance<N>(node, bits)) {
        unsigned long low = (unsigned long)bits;
        unsigned long word, base;
        if (low) {
            base = 0;
            word = low;
        } else {
            base = 32;
            word = (unsigned long)(bits >> 32);
        }
        unsigned long offset;
        if (_BitScanForward(&offset, word)) {
            unsigned long pos = offset + base;
            __assume(pos < 64);                             // keeps the sum apart from the next one
            unsigned long bit = node->firstBit + pos;
            bits &= BIT_clear_masks[bit & 63];
            return bit;
        }
    }
    return ~0UL;
}

// The result goes through a local: it keeps the jumps of `return ~0UL` from being threaded through the caller's test.
template<int N> static __forceinline unsigned long NextBit(tagSBV *&node, BitWord &bits)
{
    unsigned long bit = FindNextBit<N>(node, bits);
    return bit;
}

template<int N> static __forceinline bool IsLive(tagOPTRENAME *ren)
{
    return ren && ren->state != 3;
}

// The body stands here so that the link sees that the second argument is not read.
__declspec(noinline) void SsaOptInstantiateHshNoPhi(tagBLOCK *block, tagBLOCK *, tagOPTRENAME *rename, SSACLASS cls)
{
    SsaOptPutPhiInTupleStream(SsaOptMakeSimplePhiNode(rename->def, block), block, cls);
}

// SbvSetBit, in line here.
static __forceinline void SetBit(tagBV *bv, unsigned long bit)
{
    tagSBV *found = SbvGetOrAddNode(bv, bit);
    found->bits |= BIT_masks[bit & 63];
}

static __forceinline tagBV *NewSet()
{
    tagBV *bv = BvAllocPbv(MP_17);
    bv->pool = MP_17;
    return bv;
}

// @ 0x100da750 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,62,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,15,63,64,65,66,67,68,69,70,71,72,73,74,75,76,88,89,90,91,92,93,94,77,78,79,80,81,82,83,84,85,86,87,178,105,106,107,102,103,104,111,95,98,99,101,96,97,177,100~/126,127,128,129,130,131,132,133,134,135,136,137,138,139,140,141,142,143,144,108,112,113,109,110,114,115,116,118,122,123,119,120,121,124,125,117,145,146,147,148,149,150,151,152,153,154,155,156,157,158,159,160,161,162,163,164,165,166,167,168,169,170,171,172,173,174,175,176,179,180,181,182,183,184,185,186,187,188,189,190,191,192; lines docs/forced/100da750.txt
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
        ThreadState *state = &tls_100;
        BitWord bits = pos.bits;
        tagSBV *node = pos.node;
        for (; i != ~0UL; i = NextBit<0>(node, bits)) {
            tagOPTRENAME *ren = state->renamesThree[i];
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
            for (; i != ~0UL; i = NextBit<1>(node, bits)) {
                tagOPTRENAME *ren = tls_100.renamesOne[i];
                if (IsLive<0>(ren)) {
                    unsigned char kind = ren->def->kind;
                    if (kind == 2)
                        SetBit(block->constPhisOne, i);
                    else
                        SetBit(block->phisOne, i);
                }
            }
        }
        if (block->phisOne) {
            for (unsigned long i = SbvNextEx(block->phisOne, &pos); i != ~0UL; i = SbvNextEx(0, &pos)) {
                tagOPTRENAME *ren = tls_100.renamesOne[i];
                if (IsLive<1>(ren) && (ren->def->kind == 7 || ren->def->kind == 6))
                    SsaOptInstantiateHshNoPhi(block, from, ren, SSACLASS_ONE);
            }
        }
        if (block->constPhisOne) {
            for (unsigned long i = SbvNextEx(block->constPhisOne, &pos); i != ~0UL; i = SbvNextEx(0, &pos)) {
                tagOPTRENAME *ren = tls_100.renamesOne[i];
                if (IsLive<2>(ren) && ren->def->kind != 6 && ren->def->kind != 7) {
                    Tuple *phi = SsaOptMakeSimplePhiNode(ren->def, block);
                    SsaOptPutPhiInTupleStream(phi, block, SSACLASS_ONE);
                }
            }
        }
    } else {
        if (!block->phisTwo)
            block->phisTwo = NewSet();
        for (unsigned long i = SbvNextEx(tls_100.activeTwo, &pos); i != ~0UL; i = SbvNextEx(0, &pos)) {
            if (IsLive<3>(tls_100.renamesTwo[i]))
                SbvSetBit(block->phisTwo, i);
        }
        if (block->phisTwo) {
            for (unsigned long i = SbvNextEx(block->phisTwo, &pos); i != ~0UL; i = SbvNextEx(0, &pos)) {
                tagOPTRENAME *ren = tls_100.renamesTwo[i];
                if (IsLive<4>(ren))
                    SsaOptInstantiateHshNoPhi(block, from, ren, cls);
            }
        }
    }
}
