// A loop induction variable has no local definition and points through
// its use-def chain to the loop whose vector record identifies it.
#include "vect.h"
#include "sym.h"

class DataDependence {
    static bool DD_SimpleIVExpression(Tuple *);
};

static __forceinline unsigned char kindOf(Tuple *t) { unsigned char kind = t->kind; __assume(t != 0); return kind; }

static __forceinline int hasSymbol(Tuple *t)
{
    unsigned char kind = t->kind;
    int mask = (1 << kind) & 6;
    return mask;
}

static __forceinline Tuple *definitionOf(tagSYM *sym) { __assume(sym != 0); return sym->sdsu.definition; }

static __forceinline bool isDefined(Tuple *t)
{
    __assume(t != 0);
    int mask = 6 & (1 << t->kind);
    if (mask && definitionOf(t->sym))
        return true;
    return false;
}

static __forceinline Tuple *linkOf(Tuple *t) { __assume(t != 0); return t->ud_link; }
static __forceinline Tuple *srcOf(Tuple *t) { __assume(t != 0); return t->src; }
static __forceinline Tuple *nextOf(Tuple *t) { __assume(t != 0); return t->next; }

// A macro, so each test reads its operand (src, src->next) from the instruction again.
#define IS_LOOP_VARIABLE(t) \
    (hasSymbol(t) && !isDefined(t) && linkOf(t) && linkOf(linkOf(t)) && kindOf(linkOf(linkOf(t))) == 0x1f && \
     linkOf(t) == ((VectInfo *)linkOf(linkOf(t))->field_3c)->iv)

// @ 0x101a11d0 forced 0,6,7,8,16,17,18,25,26,19,20,21,22,23,15,9,10,11,12,13,24/1,2,3,4,5,14; spill s812
bool DataDependence::DD_SimpleIVExpression(Tuple *t)
{
    // What is left of a check of the same links: its result is not used.
    if (hasSymbol(t->get_src()) && !isDefined(t->get_src()) &&
        t->get_src()->get_ud_link() && t->get_src()->get_ud_link()->get_ud_link())
        t->get_src()->get_ud_link()->get_ud_link();

    if (IS_LOOP_VARIABLE(srcOf(t)) && (t->opcode == 0x52c || t->opcode == 0x52d))
        return true;
    if (IS_LOOP_VARIABLE(nextOf(srcOf(t))) && (t->opcode == 0x52c || t->opcode == 0x52d))
        return true;
    return false;
}
