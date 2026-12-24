// A loop induction variable has no local definition and points through
// its use-def chain to the loop whose vector record identifies it.
#include "vect.h"
#include "sym.h"

class DataDependence {
    static bool DD_SimpleIVExpression(Tuple *);
};

static __forceinline bool hasSymbol(Tuple *t)
{
    return ((1u << (t->kind & 31)) & 6) != 0;
}

static __forceinline Tuple *definition(Tuple *t)
{
    return hasSymbol(t) ? t->sym->sdsu.definition : 0;
}

static __forceinline bool isIV(Tuple *t)
{
    if (hasSymbol(t) && !definition(t)) {
        Tuple *link = t->ud_link;
        if (link && link->ud_link && link->ud_link->kind == 0x1f)
            return ((VectInfo *)link->ud_link->field_3c)->iv == link;
    }
    return false;
}

// @ 0x101a11d0 open 64% layout: the getter chain and second opcode test do not split into a cold block
bool DataDependence::DD_SimpleIVExpression(Tuple *t)
{
    // The out-of-line reads of the first use-def chain survive even
    // though the decision below re-reads the links directly.
    if (hasSymbol(t->get_src()) && !definition(t->get_src()) &&
        t->get_src()->get_ud_link() && t->get_src()->get_ud_link()->get_ud_link())
        t->get_src()->get_ud_link()->get_ud_link();

    Tuple *first = t->src;
    if (isIV(first) && (t->opcode == 0x52c || t->opcode == 0x52d))
        return true;
    return isIV(first->next) && (t->opcode == 0x52c || t->opcode == 0x52d);
}
