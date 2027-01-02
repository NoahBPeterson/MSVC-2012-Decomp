// build: ltcg /GS
// CleanSSA's proof that a definition has the value of a leaf.
#define TUPLETYPE_COPY __forceinline    // the copy is in line in rarely run code too
#include "accessors.h"
#include "context.h"
#include "symbol.h"

enum { TYPE_FLOAT = 5 };              // the base type of a float: TupleType::IsBase

// Tuple::kind
enum { KIND_SYM = 2, KIND_CONST = 7 };

extern const TupleType g_103fa2d4;

CHECKED_READ(value)

static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);           // the tables are read again at each use
    return state;
}

// The outermost set that contains this one.
static __forceinline unsigned RootSet(unsigned set)
{
    while (State()->parentSet[set])
        set = State()->parentSet[set];
    return set;
}

// Whether the outer symbol covers all of the inner one and both start at the same place.
static __forceinline bool Covers(tagSYM *inner, tagSYM *outer)
{
    return outer->root == inner->root && outer->offset <= inner->offset &&
           outer->offset + outer->size >= inner->offset + inner->size && outer->offset == inner->offset;
}

// The integer constant of a set, or 0 (CleanSsaSearchSetForIntConst, inlined).
static __forceinline Tuple *SearchSetForIntConst(unsigned set)
{
    Tuple *member = State()->members[set];
    while (member && member->kind != KIND_CONST)
        member = member->next;
    return member;
}

// Whether the SSA definition `def` is known to have the value of `leaf` in its low `width` bytes. Both sets must be in one
// tree, and `leaf` must be found in `set` itself or in one that contains it: the search starts at the original set, so that
// proofs in the sets below the root count.
// @ 0x1013f8b0 forced 0,1,23,2,3,4,5,6,7,8,9,10,11,12,13,24,36,25,26,27,28,14,15,29,30,31,37,38,39,40,41,42,32,33,34,22~,35,16,19/18,17~,20,21,43,44,45,46,47,48,49,50,51,52,53; lines docs/forced/1013f8b0.txt
int __fastcall CleanSsaProveDef1EqLeaf(unsigned set, unsigned width, unsigned def, Tuple *leaf)
{
    unsigned root = RootSet(set);
    unsigned other = tlsContext.setOf[def];
    if (!root || !other)
        return 0;
    if (root != RootSet(other))
        return 0;
    if (State()->tls_11cd0[def]->type.IsBase(TYPE_FLOAT)) {
        if (!leaf->type.IsBase(TYPE_FLOAT))
            return 0;
    } else if (leaf->type.IsBase(TYPE_FLOAT)) {
        return 0;
    }

    if (leaf->kind == KIND_CONST) {
        for (; set; set = State()->parentSet[set]) {
            Tuple *member = SearchSetForIntConst(set);
            if (!member)
                continue;
            __int64 value = leaf->value;
            if (Read_value(member) == Read_value(leaf) &&
                State()->tls_11cd0[def]->type.Size() >= width && member->type.Size() >= width)
                return 1;
            if (width == 8 && member->value == value &&
                member->type.Size() >= 4 && State()->tls_11cd0[def]->type.Size() >= 4)
                return Tuple::FixIval(leaf->value, g_103fa2d4) == leaf->value;
        }
    } else {
        for (; set; set = State()->parentSet[set]) {
            for (Tuple *member = State()->members[set]; member; member = member->next) {
                if (member->kind == KIND_SYM && Covers(leaf->sym, member->sym))
                    return 1;
            }
        }
    }
    return 0;
}
