// Fixing up front-end tuples for volatile stores and assignments.
#include "tuple.h"

struct tagSYM;
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };


// Only what this file calls (include/tuple.h declares Copy with another type for the pool).

struct tagSYM {
    char field_0[8];
    unsigned char kind;                              // +8
    char field_9[0x18 - 9];
    void *field_18;
};
struct tagTUPSTACK {
    tagTUPSTACK *next;
    Tuple *head, *tail;
    unsigned short flags;                            // +0xc
};
enum { KIND_INDIR = 6 };

void RdrHoistTupStack(tagTUPSTACK *stack);
Tuple *SduReplicateDeftree(Tuple *tree, Tuple *def, Tuple **first, Tuple **last);

static __forceinline unsigned char AliasOf(Tuple *t) { unsigned char v = t->field_3c; return v; }
// A test for one of two kinds that keeps its mask in a local (docs/codegen.md).
static __forceinline int IsSymOrReg(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// The symbol of an operand, or of the address of an indirect one.
static __forceinline tagSYM *BaseSym(Tuple *t)
{
    return t->kind == KIND_INDIR ? t->src->sym : t->sym;
}

// @ 0x101e1e80 exact
Tuple *RdrFixVolatileStore(Tuple *store, Tuple *dst)
{
    if (dst->kind == KIND_INDIR && Tuple::QuerySideEffectHelper(dst->src, 1)) {
        Tuple *address = Tuple::MakeTmpVar(dst->src->type);
        Tuple::MakeUnary(0x510, address->type, address, dst->src, Tuple::InsertBefore, store);
        Tuple *copy = Tuple::MakeIndir(dst->opcode, dst->type, 0, 0, address, 0, dst->field_28,
                                       AliasOf(dst));
        Tuple::ReplaceDst(store, dst, copy);
        dst = copy;
    }
    return dst;
}

// @ 0x101e1f90 exact
void RdrHoistMbAssign(tagTUPSTACK **stack)
{
    Tuple *t = (*stack)->tail;
    RdrHoistTupStack(*stack);
    Tuple *dst = t->dst;
    Tuple *base = dst, *copy;
    if (dst->kind == KIND_INDIR)
        base = dst->src;
    if (IsSymOrReg(base) && base->sym->field_18) {
        Tuple *first, *last;
        copy = SduReplicateDeftree(dst, t, &first, &last);
        if (BaseSym(copy)->kind == 3 && !BaseSym(copy)->field_18) {
            Tuple::InsertListAfter(t->prev, first, 0);
        } else {
            Tuple::InsertListAfter((*stack)->tail, first, 0);
            (*stack)->tail = last;
        }
    } else {
        copy = RdrFixVolatileStore(t, dst);
        if (copy->operandFlags & 0x40)
            copy = Tuple::Copy(copy, MEMPOOL_DEFAULT);
    }
    tagTUPSTACK *top = *stack;
    Tuple::InsertListAfter(top->tail, copy, 0);
    top->tail = copy;
    (*stack)->flags |= 0x20;
}
