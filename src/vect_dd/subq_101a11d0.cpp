// A loop induction variable has no local definition and points through
// its use-def chain to the loop whose vector record identifies it.
#include "vect.h"
#include "sym.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

class DataDependence {
    static bool DD_SimpleIVExpression(Tuple *);
};

static __forceinline unsigned char kindOf(Tuple *t) { unsigned char kind = t->kind; _ReadWriteBarrier(); return kind; }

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
static __forceinline Tuple *nextOf(Tuple *t) { Tuple *next = t->next; _ReadWriteBarrier(); return next; }

static __forceinline bool isLoopVariable(Tuple *t)
{
    if (isDefined(t))
        return false;
    if (!linkOf(t))
        return false;
    _ReadWriteBarrier();
    if (!linkOf(linkOf(t)))
        return false;
    
    if (kindOf(linkOf(linkOf(t))) != 0x1f)
        return false;
    if (linkOf(t) != ((VectInfo *)linkOf(linkOf(t))->field_3c)->iv)
        return false;
    return true;
}

// The same test for the second operand: the original walks the links in a variable here and loads them again after.
static __forceinline bool isNextLoopVariable(Tuple *t)
{
    if (isDefined(t))
        return false;
    Tuple *link = t;
    if (!linkOf(link))
        return false;
    _ReadWriteBarrier();
    link = linkOf(link);
    if (!linkOf(link))
        return false;
    _ReadWriteBarrier();
    if (kindOf(linkOf(linkOf(t))) != 0x1f)
        return false;
    if (linkOf(t) != ((VectInfo *)linkOf(linkOf(t))->field_3c)->iv)
        return false;
    return true;
}

// @ 0x101a11d0 open 94% regalloc: with t esi, src edx, the next operand and the constant 6 edi, and a second stack slot (csplit) forced,
// what is left is one copy (mov eax, edi) before the second walk, which no spelling or copyprop line gave, and the order of one load
bool DataDependence::DD_SimpleIVExpression(Tuple *t)
{
    // What is left of a check of the same links: its result is not used.
    if (hasSymbol(t->get_src()) && !isDefined(t->get_src()) &&
        t->get_src()->get_ud_link() && t->get_src()->get_ud_link()->get_ud_link())
        t->get_src()->get_ud_link()->get_ud_link();

    Tuple *src = t->src;
    if (hasSymbol(src) && isLoopVariable(src) && (t->opcode == 0x52c || t->opcode == 0x52d))
        return true;
    if (hasSymbol(nextOf(src)) && isNextLoopVariable(nextOf(src)) && (t->opcode == 0x52c || t->opcode == 0x52d))
        return true;
    return false;
}
