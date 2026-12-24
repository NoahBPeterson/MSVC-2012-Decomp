// build: ltcg
// @ 0x10160530 forced 0,9,11,13,14,15,18,16,17,19,20,21,22,25,26,27,33,12,38,23,24,34,35,36,37,28,32,1,2,3,4,8,5,29,30,31,10,6,7~
// DD_CreateEquations_ParseArrayBase: parses an array base expression into equations.
#include "tuple.h"
#include "accessors.h"
CHECKED_READ(next)
CHECKED_READ(kind)
CHECKED_READ(definition)

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0xf];
    Tuple *definition;      // 0x18
};

class DataDependence {
    static bool DD_IsAPseudoDimension(Tuple *);
    static unsigned char __fastcall DD_CreateEquations_ParseArrayBase(
        Tuple *, Tuple *, Tuple **, Tuple **, bool *, __int64 *, int *);
};

static __forceinline unsigned char kindOf(Tuple *t) { unsigned char kind = t->kind; __assume(t != 0); return kind; }
static __forceinline Tuple *volatileNext(Tuple *t) { return *(Tuple *volatile *)&t->next; }
static __forceinline int kindMask(unsigned char kind)
{
    int mask = (1u << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool hasDefinition(Tuple *t)
{
    return kindMask(t->kind) && t->sym->definition != 0;
}

static __forceinline bool isMarkedConstant(Tuple *t)
{
    return t->kind == 7 && (t->condition & 0x1f) == 0x1f;
}

unsigned char __fastcall DataDependence::DD_CreateEquations_ParseArrayBase(
    Tuple *base, Tuple *expr, Tuple **symbol, Tuple **owner, bool *hasOffset, __int64 *offset, int *count)
{
    if (expr->opcode == 0x52e) {
        Tuple *s = expr->src;
        if (isMarkedConstant(s) || (kindOf(Read_next(s)) == 7 && (volatileNext(s)->condition & 0x1f) == 0x1f))
            return 1;
        if (DD_IsAPseudoDimension(s) || DD_IsAPseudoDimension(s->next))
            return 1;
    } else if (expr->opcode == 0x510) {
        if (((unsigned short)base->type.bits & 0xfff) == 1)
            return 1;
    }
    if (expr->opcode != 0x52c)
        return 0;
    bool known = hasDefinition(expr->src) || hasDefinition(expr->src->next);
    for (Tuple *s = expr->src; s; s = s->next) {
        if ((s->kind == 2 || s->kind == 3) && known) {
            *symbol = s;
            *owner = expr;
            ++*count;
        } else {
            unsigned char good;
            if (kindMask(s->kind) && Read_definition(s->sym)) {
                good = DD_CreateEquations_ParseArrayBase(base, Read_definition(s->sym), symbol, owner,
                                                         hasOffset, offset, count);
            } else if (s->kind == 7 && (s->condition & 0x1f) == 0x1e && known) {
                *hasOffset = true;
                *offset += *(__int64 *)&s->field_28;
                continue;
            } else {
                good = 0;
            }
            if (!good)
                return 0;
        }
    }
    return 1;
}
