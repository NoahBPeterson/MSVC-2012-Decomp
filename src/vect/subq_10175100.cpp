// VECT_VectorizeMemoryAccess(Tuple *mem, Tuple *loop, bool *contiguous):
// decide whether the memory access can be vectorised in the loop, and whether
// it is contiguous. Reconstructed from the code of 17.00.61030.
#include <vect.h>
#include "accessors.h"

struct AccessTerm {
    AccessTerm *next;              // 0x00
    Tuple *iv;                     // 0x04
    char pad_8[8];
    int field_10;                  // 0x10
    int field_14;                  // 0x14
    char pad_18[2];
    bool field_1a;                 // 0x1a
};

struct AccessSubscript {
    AccessSubscript *next;         // 0x00
    AccessTerm *terms;             // 0x04
    Tuple *ref;                    // 0x08
};

// The list of subscripts starts in the record itself.
struct AccessInfo : AccessSubscript {
    char pad_c[0x24];
    bool field_30;                 // 0x30
    char pad_31[2];
    bool field_33;                 // 0x33
};

struct tagSYM {
    char pad_0[0x18];
    Tuple *def;                    // 0x18
    char pad_1c[4];
    int id;                        // 0x20
};

CHECKED_READ(kind)
CHECKED_READ(next)
CHECKED_READ(field_3c)
CHECKED_READ(id)

struct SizedType {
    unsigned short size : 12;
};

// An integer constant: 64 bits at 0x28.
struct ConstLeaf {
    char pad_0[0x28];
    __int64 value;                 // 0x28
};

static __forceinline tagSYM *SymOf(Tuple *t) { return *(tagSYM **)((char *)t + 0x24); }
static __forceinline Tuple *LoopIv(Tuple *loop) { return ((VectInfo *)Read_field_3c(loop))->iv; }
static __forceinline bool SameSym(Tuple *a, Tuple *b) { return SymOf(a)->id == SymOf(b)->id; }
union StrideValue {
    __int64 whole;
    int low;                       // only this half is set and compared for a plain step
};

static __forceinline __int64 ConstValue(Tuple *t) { return ((ConstLeaf *)t)->value; }
static __forceinline bool IsConst(Tuple *t) { return Read_kind(t) == 7; }
static __forceinline bool IsTyped(Tuple *t) { return (t->condition & 0x1f) == 0x1f; }
static __forceinline unsigned SizeOf(Tuple *t) { return ((SizedType *)&t->type)->size; }

// @ 0x10175100 forced 0,1,6,7,8,10,11,12,13,14,18,19,20,17,29,30,31,32,33,34,35,36,37,38,40,41,43,2,3,4,5,27,28,21,24,25,26,15,16,9,39,42/22,23; reg _contiguous$1#1 edx; reg s308 edx; cse L31 off; cse L32 off; cse L33 off; cse L35 off; cse L36 off
bool __fastcall VECT_VectorizeMemoryAccess(Tuple *mem, Tuple *loop, bool *contiguous)
{
    AccessInfo *info = (AccessInfo *)mem->field_14;
    // The original tests the first subscript's next before it stores through `contiguous`, so it knew that the two do
    // not overlap (from the whole-program link, we suppose). __restrict tells this build.
    bool *__restrict result = contiguous;
    *result = false;
    AccessSubscript *sub = info;
    for (; sub->next; sub = sub->next)
        for (AccessTerm *term = sub->terms; term; term = term->next)
            if (term->iv && SameSym(term->iv, LoopIv(loop)))
                return false;

    if (info->field_33) {
        *result = true;
        return true;
    }
    if (!info->field_30) {
        Tuple *def = SymOf(sub->ref)->def;
        StrideValue stride;
        stride.low = 0;
        switch (def->opcode) {
        case 0x510:
        case 0x514:
            if (((SizedType *)&mem->type)->size == 1)
                stride.low = 1;
            break;
        case 0x52e: {
            Tuple *leaf = def->src;
            if (IsConst(leaf) && IsTyped(leaf))
                stride.whole = ConstValue(leaf);
            else if (IsConst(Read_next(leaf)) && IsTyped(Read_next(leaf)))
                stride.whole = ConstValue(Read_next(leaf));
            else if (IsConst(leaf) && !IsConst(Read_next(leaf)))
                stride.whole = ConstValue(leaf);
            else if (!IsConst(leaf) && IsConst(Read_next(leaf)))
                stride.whole = ConstValue(Read_next(leaf));
            break;
        }
        }
        if ((unsigned)stride.low != SizeOf(mem))
            return false;
    }

    bool found = false;
    AccessTerm *term = sub->terms;
    do {
        if (term->iv && SameSym(term->iv, LoopIv(loop))) {
            found = true;
            if (term->field_10)
                return false;
            if (term->field_14)
                return false;
            if (!term->field_1a)
                *result = true;
        }
        term = term->next;
    } while (term);
    return found;
}
