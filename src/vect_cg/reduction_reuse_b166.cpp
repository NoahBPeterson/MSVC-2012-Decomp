// build: ltcg
// The test that decides whether a vectorised reduction is unrolled (vect_cg.obj).
#include "tuple.h"

struct LoopInfo {
    char field_0[0xb0];
    unsigned char field_b0;
};

// What field_14 of a definition points to.
struct DefinitionInfo {
    char field_0[0x30];
    unsigned char field_30;
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                   // 0x1c
    char field_20[0x8c];
    Tuple *loopTuple;               // 0xac: its field_3c is the loop's LoopInfo
};

struct tagSYM {
    char field_0[0xc];
    tagSYM *base;                   // 0x0c
    char field_10[8];
    Tuple *definition;              // 0x18
    char field_1c[4];
    int number;                     // 0x20
};

enum { KIND_VAR = 2, OP_SKIPPED = 0x529, OP_512 = 0x512 };

// The bodies of tuple/search.cpp and tuple/instrblock.cpp: the linked caller relies on the registers they leave alone.
__declspec(noinline) Tuple *Tuple::FindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if (t->flags & TUPLE_IS_INSTR)
            return t;
    return 0;
}

__declspec(noinline) Tuple *Tuple::FindPrevInstr(Tuple *t)
{
    for (t = t->prev; t; t = t->prev)
        if (t->flags & TUPLE_IS_INSTR)
            return t;
    return 0;
}

__declspec(noinline) tagBLOCK *Tuple::FindBlock(Tuple *t)
{
    do {
        if (t->kind == KIND_BLOCK)
            return (tagBLOCK *)t->field_28;
        t = t->prev;
    } while (t);
    return 0;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline Tuple *DefinitionOf(tagSYM *sym)
{
    __assume(sym != 0);
    return sym->definition;
}

static __forceinline tagSYM *SymOf(Tuple *t)
{
    __assume(t != 0);
    return t->sym;
}

static __forceinline tagSYM *BaseOf(tagSYM *s)
{
    __assume(s != 0);
    return s->base;
}

// Keeps the mask in a local: the original has `and eax, 6`, not a `test`.
static __forceinline int IsSymLeaf(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// VECT_GenerateScalarReductionCode unrolls the reduction when this says yes. `instr` has to use what `def` defines and
// to write the variable that `def` reads first; only tuples with opcode 0x529 may follow `instr` or precede its block;
// and the second source of `def` has to come from a tuple with opcode 0x512.
// @ 0x10176e50 forced 0,1,2,5,6,8,7,18,9,10,11,12,13,14,15,16,17,19/3,4; shrinkwrap off; reg s29 edx; reg s421 eax; reg s420 ecx
unsigned char __fastcall sub_10176e50(Tuple *instr, Tuple *def)
{
    if (instr->src->sym->definition != def)
        return false;
    if (((LoopInfo *)Tuple::FindBlock(instr)->loopTuple->field_3c)->field_b0)
        return false;
    for (Tuple *t = Tuple::FindNextInstr(instr); t; t = Tuple::FindNextInstr(t))
        if (t->opcode != OP_SKIPPED)
            return false;
    Tuple *p = ((tagBLOCK *)instr->field_2c)->first;
    while ((p = Tuple::FindPrevInstr(p)) != 0)
        if (p->opcode != OP_SKIPPED)
            return false;
    Tuple *dst = instr->dst;
    if (KindOf(dst) != KIND_VAR)
        return false;
    Tuple *src = def->src;
    if (KindOf(src) != KIND_VAR)
        return false;
    if (SymOf(dst)->base->number != SymOf(src)->base->number)
        return false;
    Tuple *other = src->next;
    if (IsSymLeaf(other) && DefinitionOf(other->sym) && DefinitionOf(other->sym)->opcode == OP_512) {
        DefinitionInfo *link = (DefinitionInfo *)DefinitionOf(other->sym)->field_14;
        if (link && !link->field_30)
            return true;
    }
    return false;
}
