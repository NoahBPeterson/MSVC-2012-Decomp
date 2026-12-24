// LoptGetCommonBase (globlopt.obj): the common base of an induction variable used twice in a loop. For a load or
// for a sum (0x52d) whose operands are of kind 3 or 4, the common base of the second operand and of `c` is rebuilt
// for the first operand; for 0x516 the second operand is the base when it depends on `c`. A base whose symbol has no
// list at +0x5c is made into a new induction variable (LoptRegenIV); otherwise the loop's block is searched for the
// assignment to it.
#include "tuple.h"

struct tagLOOP;
struct tagFUNC;

struct tagSYM {
    unsigned char pad_0[0x5c];
    void *field_5c;                                // 0x5c
};

struct Block {
    unsigned char pad_0[0x1c];
    Tuple *first;                                  // 0x1c
    Tuple *last;                                   // 0x20
};

struct tagLOOP {
    unsigned char pad_0[0x10];
    Block *body;                                   // 0x10
};

Tuple *__fastcall LoptFindCommonBase(Tuple *a, Tuple *b);
Tuple *__fastcall LoptBuildNewCommonBase(Tuple *a, Tuple *b, Tuple *extra);
unsigned char __fastcall HshDependsOn(Tuple *a, Tuple *b);
Tuple *__fastcall LoptRegenIV(Tuple *iv, TupleType type, Tuple *exprType, unsigned long flags, tagSYM *sym,
                              int unused, tagLOOP *loop, tagFUNC *func);

// Is the operand of a kind a common base can be built for (3 or 4)? With the kind in a local of its own the operand's
// register is free again for the mask.
static __forceinline bool kindMask(Tuple *t)
{
    unsigned char kind = t->kind;
    unsigned mask = (1u << kind) & 0x18;
    return mask != 0;
}

// @ 0x10159c60 forced 0,9,10,8,23,1,2,3,4,11,12,13,14,15,22,16,17,19,20,18,21,5,6,7; frame align pad; reg _result$1 ebx; prio _result$1 first; reg _sym$1 ecx
Tuple *__fastcall LoptGetCommonBase(Tuple *a, Tuple *b, Tuple *c, Tuple *d, unsigned long k, tagLOOP *loop,
                                    tagFUNC *func)
{
    Tuple *result = 0;
    Tuple *base = 0;
    tagSYM *sym;
    TupleType type;
    // One pass: the 0x516 case is done after its base is the second operand; the others go on to build one.
    do {
        Tuple *s;
        switch (a->opcode) {
        case 0x510:
            s = a->src;
            break;
        case 0x516:
            if (!kindMask(a->src) || !HshDependsOn(c, b))
                return 0;
            base = b;
            type = b->type;
            sym = b->sym;
            continue;
        case 0x52d:
            if (!kindMask(a->src))
                return 0;
            s = a->src->next;
            break;
        default:
            return 0;
        }
        if (!kindMask(s))
            return 0;
        Tuple *found = LoptFindCommonBase(b, c);
        if (!found)
            return 0;
        base = LoptBuildNewCommonBase(found, b, a->src);
        sym = base->sym;
        type = base->type;
    } while (false);
    if (!sym)
        return 0;
    if (!sym->field_5c) {
        result = LoptRegenIV(base, type, d, k, b->sym, 1, loop, func);
    } else {
        for (Tuple *t = loop->body->first->next; t != loop->body->last; t = t->next) {
            if (t->opcode == 0x510 && !Tuple::CmpLeafs(base, t->dst)) {
                result = t;
                break;
            }
        }
    }
    return result;
}
