// build: /O2 /Oy-
#include "tuple.h"
#include "sym.h"

unsigned __fastcall OptHashNode(Tuple *t);
int __fastcall OptCmpHashVal(Tuple *a, Tuple *b);
template<class T> T *MscMergeSort(T *list, int (*cmp)(T *, T *), T **tail);

// The attributes of an intrinsic, by intrinsic number.
struct tagINTR_INFO {
    unsigned __int64 flags;     // 0x800000: the intrinsic is commutative
    char field_8[0x10];
};
extern const tagINTR_INFO Intrin_attrs[];

// Plain accessors, with no assertion in any of them. c2 folds what an accessor returns into its use, and then shares equal
// reads, unless an `__assume` still lies ahead (GoptSingleUseCopyProp, src/globopt/singleusecopyprop.cpp). The one
// assertion of OptLeftWeightTree stands behind its loops, so the reads in the loops stay apart and those after it are folded.
static __forceinline unsigned char KindOf(Tuple *t) { return t->kind; }
static __forceinline Tuple *SrcOf(Tuple *t) { return t->src; }
static __forceinline Tuple *DstOf(Tuple *t) { return t->dst; }
static __forceinline tagSYM *SymOf(Tuple *t) { return t->sym; }
static __forceinline Tuple *DefOf(tagSYM *sym) { return sym->sdsu.definition; }

// While the operands are weighed, +0x18 of each one (Tuple::prev) holds its sort weight: bits 24..31 the
// Sethi-Ullman number, 16..23 the node count, 0..15 the hash (OptHashNode). OptCmpHashVal sorts by it.
#define WEIGHT(t) (*(unsigned *)&(t)->prev)
static __forceinline unsigned WeightOf(Tuple *t) { return WEIGHT(t); }
#define WEIGHT_COUNT(t) ((WeightOf(t) >> 16) & 0xff)
#define WEIGHT_SU(t) (WeightOf(t) >> 24)
#define MAKE_WEIGHT(su, count, hash) (((hash) & 0xffff) | (((unsigned char)(count) | (su) << 8) << 16))

// Tuple kinds: 1 and 2 are symbol leaves (a SYM at +0x24), 5 and 6 memory leaves (base at +0x30, index at +0x34),
// 7 and 8 constants; 1..11 are leaves, the rest instructions (14 a call, 0x12 an intrinsic).
// The mask is kept in a local for the original's `and` (docs/codegen.md).
static __forceinline int KindMask(Tuple *t, int kinds) { int mask = (1 << KindOf(t)) & kinds; return mask; }
#define IS_SYM_LEAF(t) KindMask(t, 6)
#define IS_MEM_LEAF(t) KindMask(t, 0x60)
#define IS_LEAF(t) KindMask(t, 0xffe)
#define IS_CONST(t) KindMask(t, 0x180)

// The single tuple that defines a symbol leaf's symbol, or null.
#define DEFINITION(t) DefOf(SymOf(t))
#define HAS_DEF(t) ((t) && IS_SYM_LEAF(t) && DEFINITION(t))

Tuple *__fastcall OptLeftWeightTree(Tuple *t);

// The 2005 and 2008 compilers have this as a function of its own, OptNodeComplexity. The profile had it inlined at both calls.
static __forceinline unsigned OptNodeComplexity(Tuple *t)
{
    unsigned su, count;
    if (IS_LEAF(t)) {
        count = !IS_CONST(t);
        return MAKE_WEIGHT(0, count, OptHashNode(t));
    } else {
        Tuple *operand = SrcOf(t), *next;
        if (operand) {
            count = WEIGHT_COUNT(operand) + 1;
            su = WEIGHT_SU(operand);
            for (operand = operand->next; operand; operand = next) {
                next = operand->next;
                count += WEIGHT_COUNT(operand);
                if (WEIGHT_SU(operand) > su)
                    su = WEIGHT_SU(operand) + 1;
                else if (WEIGHT_SU(operand) == su)
                    su++;
            }
        } else {
            su = 0;
            count = 0;
        }
        if (KindOf(t) == 0xe)
            su += 7;
        else if (KindOf(t) == 0x12)
            su += 5;
    }
    return MAKE_WEIGHT(su, count, OptHashNode(t));
}

// Weighs the operands of an expression bottom up and sorts those of a commutative operator, the heavier ones first.
// @ 0x100abf60 forced 0,6,7,9,11,38,39,40,13,14,15,16,17,18,23,21,30,41,32,33,3,4,1,5,26,27,46,42,61,62,44,45,19,20,8,50,51,52,12,2,10,53,54,55,75,28,29,47,48,49,74,35,36,37,64,65,43,24,25,34,63,31/56,66,67,68,77,76,69,70,71,57,58,59,72,73,60,22; counts entry=1000 fill; conv ??$MscMergeSort@VTuple@@@@YIPAVTuple@@PAV0@P6IH00@ZPAPAV0@@Z dead=2; frame align pad; prio s1101 first; reg t edi; reg operand$1 ecx; reg s1101 ecx; reg t941 bl; reg s1124 ebx; prio s1124 first; cse L15#10 off; swap 184; swap 235; reg t924 ecx; ftail L19#1 off
Tuple *__fastcall OptLeftWeightTree(Tuple *t)
{
    Tuple *s;
    if (!t->src)
        return t;
    for (s = t->src; s; s = s->next) {
        if (IS_SYM_LEAF(s) && DEFINITION(s))
            WEIGHT(s) = WEIGHT(OptLeftWeightTree(DEFINITION(s)));
        else if (IS_MEM_LEAF(s) && HAS_DEF(SrcOf(s)))
            WEIGHT(s) = WEIGHT(OptLeftWeightTree(DEFINITION(SrcOf(s))));
        else if (IS_MEM_LEAF(s) && HAS_DEF(DstOf(s)))
            WEIGHT(s) = WEIGHT(OptLeftWeightTree(DEFINITION(DstOf(s))));
        else if (!IS_LEAF(s))
            OptLeftWeightTree(s);
        else
            WEIGHT(s) = OptNodeComplexity(s);
    }
    for (s = t->dst; s; s = s->next) {
        if (IS_MEM_LEAF(s) && HAS_DEF(SrcOf(s)))
            WEIGHT(s) = WEIGHT(OptLeftWeightTree(DEFINITION(SrcOf(s))));
        else if (IS_MEM_LEAF(s) && HAS_DEF(DstOf(s)))
            WEIGHT(s) = WEIGHT(OptLeftWeightTree(DEFINITION(DstOf(s))));
    }
    __assume(t != 0);       // that an assertion stood here is inferred from the reads; what it said is not known
    switch (t->opcode) {
    case 0x52c: case 0x52e: case 0x531: case 0x532: case 0x533: case 0x53f: case 0x540:
        t->src = MscMergeSort(t->src, OptCmpHashVal, (Tuple **)0);
        break;
    default:
        if (KindOf(t) == 0x12 && (Intrin_attrs[t->intrinNum].flags & 0x800000))
            t->src = MscMergeSort(t->src, OptCmpHashVal, (Tuple **)0);
        break;
    }
    WEIGHT(t) = OptNodeComplexity(t) | OptHashNode(t);
    return t;
}
