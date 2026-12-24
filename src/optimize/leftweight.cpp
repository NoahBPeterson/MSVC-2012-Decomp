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

// The assertion after each read keeps the value in a register of its own, as the original does.
static __forceinline unsigned char KindOf(Tuple *t) { unsigned char kind = t->kind; __assume(t != 0); return kind; }
static __forceinline Tuple *SrcOf(Tuple *t) { Tuple *src = t->src; __assume(t != 0); return src; }
static __forceinline Tuple *DstOf(Tuple *t) { Tuple *dst = t->dst; __assume(t != 0); return dst; }
static __forceinline tagSYM *SymOf(Tuple *t) { tagSYM *sym = t->sym; __assume(t != 0); return sym; }

// While the operands are weighed, +0x18 of each one (Tuple::prev) holds its sort weight: bits 24..31 the
// Sethi-Ullman number, 16..23 the node count, 0..15 the hash (OptHashNode). OptCmpHashVal sorts by it.
#define WEIGHT(t) (*(unsigned *)&(t)->prev)
#define WEIGHT_COUNT(t) ((unsigned char)(WEIGHT(t) >> 16))
#define WEIGHT_SU(t) ((unsigned char)(WEIGHT(t) >> 24))

// Tuple kinds: 1 and 2 are symbol leaves (a SYM at +0x24), 5 and 6 memory leaves (base at +0x30, index at +0x34),
// 7 and 8 constants; 1..11 are leaves, the rest instructions (14 a call, 0x12 an intrinsic).
// The mask is kept in a local for the original's `and` (docs/codegen.md).
static __forceinline int KindMask(Tuple *t, int kinds)
{
    int mask = (1 << KindOf(t)) & kinds;
    if (!mask)
        return 0;
    return mask;
}
#define IS_SYM_LEAF(t) KindMask(t, 6)
#define IS_MEM_LEAF(t) KindMask(t, 0x60)
#define IS_LEAF(t) KindMask(t, 0xffe)
#define IS_CONST(t) KindMask(t, 0x180)

// The single tuple that defines a symbol leaf's symbol, or null.
#define DEFINITION(t) (SymOf(t)->sdsu.definition)
#define HAS_DEF(t) ((t) && IS_SYM_LEAF(t) && DEFINITION(t))

Tuple *__fastcall OptLeftWeightTree(Tuple *t);

// The 2005 and 2008 compilers have this as a function of its own, OptNodeComplexity.
static __forceinline unsigned OptNodeComplexity(Tuple *t)
{
    unsigned su, count;
    if (IS_LEAF(t)) {
        count = !IS_CONST(t);
        return ((unsigned char)count << 16) | (OptHashNode(t) & 0xffff);
    } else {
        Tuple *s = SrcOf(t), *next;
        if (s) {
            count = WEIGHT_COUNT(s) + 1;
            su = WEIGHT_SU(s);
            for (s = s->next; s; s = next) {
                next = s->next;
                count += WEIGHT_COUNT(s);
                if (WEIGHT_SU(s) > su)
                    su = WEIGHT_SU(s) + 1;
                else if (WEIGHT_SU(s) == su)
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
    return (su << 24) | ((unsigned char)count << 16) | (OptHashNode(t) & 0xffff);
}

// @ 0x100abf60 open 85% layout: whole body, OptNodeComplexity inlined at both calls as the profile did; left: the
// profile's block order (195 bytes are the inlined copy's rare half), the constant 1 of each kind test loaded anew where
// ours keeps it in a register, the byte loads of the weights, t in edi, and MscMergeSort's unread third argument, a stray
// register there. A search over register, priority and spill lines stops at about 90 differing instructions; the weight as bitfields (count, su) gives the original's shifts in one of the two copies but 82% as a whole
Tuple *__fastcall OptLeftWeightTree(Tuple *t)
{
    Tuple *s;
    if (!SrcOf(t))
        return t;
    for (s = SrcOf(t); s; s = s->next) {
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
    for (s = DstOf(t); s; s = s->next) {
        if (IS_MEM_LEAF(s) && HAS_DEF(SrcOf(s)))
            WEIGHT(s) = WEIGHT(OptLeftWeightTree(DEFINITION(SrcOf(s))));
        else if (IS_MEM_LEAF(s) && HAS_DEF(DstOf(s)))
            WEIGHT(s) = WEIGHT(OptLeftWeightTree(DEFINITION(DstOf(s))));
    }
    switch (t->opcode) {
    case 0x52c: case 0x52e: case 0x531: case 0x532: case 0x533: case 0x53f: case 0x540:
        t->src = MscMergeSort(SrcOf(t), OptCmpHashVal, (Tuple **)0);
        break;
    default:
        if (KindOf(t) == 0x12 && (Intrin_attrs[t->intrinNum].flags & 0x800000))
            t->src = MscMergeSort(SrcOf(t), OptCmpHashVal, (Tuple **)0);
        break;
    }
    WEIGHT(t) = OptNodeComplexity(t) | OptHashNode(t);
    return t;
}
