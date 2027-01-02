// The profile's view of a function: a checksum of the tuples that carry probes, and the counts of loop back edges.
#include "block.h"
#include "tuple.h"
#include "symbol.h"
struct LabelTarget;
struct LabelTarget {
    char field_0[0x28];
    tagBLOCK *block;
};
struct BranchCounts {
    char field_0[0x20];
    __int64 taken, notTaken;
};
struct SwitchBody { Tuple *first; };

enum {
    KIND_DATA = 4, KIND_BRANCH = 0x11, KIND_ENTRY = 0x13, KIND_CALL = 0x1a, SYM_INTRINSIC = 0x1f,
    OP_CALL = 0x545, OP_SWITCH = 0x579, OP_57B = 0x57b,
};
struct tagARC {
    int field_0;
    tagARC *next;
    tagBLOCK *from, *to;                             // +8, +0xc
    char field_10[8];
    __int64 count;                                   // +0x18
};

extern "C" unsigned __cdecl _rotl(unsigned, int);
#pragma intrinsic(_rotl)
int PogoTupNeedsSimpleProbe(Tuple *t);
int PogoTupNeedsValueProbe(Tuple *t);

// The kind behind an assertion: it is loaded into a register before it is compared.
template<class T> static __forceinline unsigned char KindOf(T *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// The kind of a symbol is the byte at 0x35, which tagSYM has as kind_35 (its kind at 0x8 is another one).
static __forceinline unsigned char KindOf(tagSYM *sym)
{
    unsigned char kind = sym->kind_35;
    __assume(sym != 0);
    return kind;
}

static __forceinline int IsData(Tuple *t)
{
    int isData = KindOf(t) == KIND_DATA;
    __assume(t != 0);
    return isData;
}

// @ 0x1020aaa0 exact
long PogoFgComputeChecksumHelper(long hash, Tuple *t)
{
    for (; t; t = t->next) {
        if (PogoTupNeedsSimpleProbe(t) || PogoTupNeedsValueProbe(t) ||
            (t->kind == KIND_CALL && KindOf(t->indirectSym) != SYM_INTRINSIC) || t->opcode_u32 == OP_SWITCH ||
            t->opcode_u32 == OP_57B) {
            hash = _rotl(hash, 5) ^ t->kind;
            if (t->opcode_u32 == OP_CALL && t->src)
                hash = _rotl(hash, 5) ^ IsData(t->src);
        }
        if (t->opcode_u32 == OP_SWITCH)
            hash = PogoFgComputeChecksumHelper(hash, ((SwitchBody *)t->field_3c)->first);
    }
    return hash;
}

static __forceinline SwitchBody *BranchBody(Tuple *t) { SwitchBody *b = (SwitchBody *)t->field_3c; __assume(t != 0); return b; }
static __forceinline int IsConditionalBranch(Tuple *t)
{
    return t->kind == KIND_BRANCH &&
           (BranchBody(t) || t->opcode_u32 == 0x54d ||
            (t->opcode_u32 > 0x5bb && t->opcode_u32 < 0x71d && t->opcode_u32 != 0x627 && t->opcode_u32 != 0x63f &&
             t->opcode_u32 != 0x6ae && t->opcode_u32 != 0x6af));
}

// @ 0x1020a3f0 exact
__int64 PogoFgBackArcCount(tagARC *arc)
{
    Tuple *branch = arc->from->end->prev;
    if (IsConditionalBranch(branch)) {
        BranchCounts *counts = (BranchCounts *)branch->field_28;
        if (((LabelTarget *)branch->src->sym->label)->block == arc->to)
            return counts->taken;
        return counts->notTaken;
    }
    __int64 total = 0;
    for (tagARC *pred = arc->from->preds; pred; pred = pred->next) {
        if (pred->from->end->prev->kind == KIND_ENTRY)
            total += pred->count;
        else
            total += PogoFgBackArcCount(pred);
    }
    return total;
}
