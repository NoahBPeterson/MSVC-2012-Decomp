#include "tuple.h"
struct Term {
    Term *next;
    Tuple *tuple;
};
struct Subscript {
    Subscript *next;
    Term *terms;
};
class DataDependence {
    static bool DD_LoopNotCanonical(Tuple *t);
    static bool DD_SubscriptNotCanonical(Subscript *s);
};

// True when a subscript uses a loop that does not count by one.
// @ 0x101a4520 forced 0,1,8,9,10,11,13,14,2,3,4,5,6,7,12
bool DataDependence::DD_SubscriptNotCanonical(Subscript *s)
{
    for (; s; s = s->next)
        for (Term *term = s->terms; term; term = term->next)
            if (term->tuple) {
                Tuple *loop = term->tuple->prev;
                if (!loop || loop->opcode != 0x556)
                    loop = loop->prev;
                if (DD_LoopNotCanonical(loop))
                    return true;
            }
    return false;
}
