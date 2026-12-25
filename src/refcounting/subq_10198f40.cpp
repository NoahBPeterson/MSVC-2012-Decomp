// refcounting.obj: RefCounting::CopySdsuLeaf - replicates the definition tree of a reference instruction's operand, puts
// the copy behind `*where` and returns the operand that reads it (the operand itself when nothing defines it).
// build: ltcg

#include "tuple.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;                             // 0x08
    char field_9[0xf];
    Tuple *definition;                              // 0x18
};

class RefCounting {
    static Tuple *CopySdsuLeaf(Tuple *leaf, Tuple *ref, Tuple **where);
};

// noalias: it stores through `first` and `last` and keeps neither address (src/sdsu/savant_b187.cpp and savant_b140.cpp),
// as the original's whole-program link knew: `last` is not read again after the later calls.
__declspec(noalias) Tuple *SduReplicateDeftree(Tuple *leaf, Tuple *user, Tuple **first, Tuple **last);
void SduMoveTreeAfter(Tuple *where, Tuple *t);

// The body from src/tuple/operands.cpp. The link sees that it leaves ecx and edx alone, and the caller does not load the
// arguments of ReplaceDst and ReplaceSrc again.
__declspec(noinline) unsigned char Tuple::QueryDefsLeaf(Tuple *instr, Tuple *leaf)
{
    for (Tuple *p = instr->dst; p; p = p->next)
        if (p == leaf)
            return 1;
    return 0;
}

enum { KIND_INDIR = 6, SYM_AUTO = 3 };

// Kinds 1 and 2: a register, which has a symbol.
static __forceinline int IsReg(Tuple *t) { return 1 << t->kind & 6; }
// Kinds 5 and 6: an operand with a base (src) and an index (dst).
static __forceinline int HasBase(Tuple *t) { return 1 << t->kind & 0x60; }

static __forceinline bool HasDefinition(Tuple *t)
{
    return IsReg(t) && t->sym->definition;
}

// A register that stands for an automatic variable and has no definition of its own.
static __forceinline bool IsUndefined(Tuple *t)
{
    return IsReg(t) && t->sym->kind == SYM_AUTO && !t->sym->definition;
}

// @ 0x10198f40 forced 0,7,8,22,23,1,2,3,9,12,13,14,15,20,21/4,5,6,10,11,16,17,18,19
Tuple *RefCounting::CopySdsuLeaf(Tuple *leaf, Tuple *ref, Tuple **where)
{
    Tuple *after = *where;
    if ((HasBase(leaf) && ((leaf->src && HasDefinition(leaf->src)) || (leaf->dst && HasDefinition(leaf->dst))))
        || HasDefinition(leaf)) {
        Tuple *first, *last;
        Tuple *copy = SduReplicateDeftree(leaf, 0, &first, &last);
        if (IsUndefined(copy) || (copy->kind == KIND_INDIR && IsUndefined(copy->src))) {
            if (Tuple::QueryDefsLeaf(ref, leaf))
                Tuple::ReplaceDst(ref, leaf, copy);
            else
                Tuple::ReplaceSrc(ref, leaf, copy);
            SduMoveTreeAfter(after, last);
        } else
            Tuple::InsertListAfter(after, first, last);
        *where = last;
        return copy;
    }
    return leaf;
}
