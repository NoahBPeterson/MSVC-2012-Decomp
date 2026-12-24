// @ 0x101661d0 forced 0,2,3,4,5,6,7,8,9,10,11,28,29,30,12,13,14,19,20,21,22,23,24,25,26,27,15,16,17,18,1; cse L14#2 off
// DataDependence::DD_SecondaryIVIncrementedProperly: the secondary induction variable's
// increment is proper when the phi has a positive step and a use in the same addition.
#include "vect.h"
#include "accessors.h"

struct tagSYM {
    char field_0[0x18];
    Tuple *definition;
};

// A kind-7 operand holds a signed 64-bit step in the two words at 0x28.
struct IntConstant {
    char field_0[0x28];
    __int64 value;
};

CHECKED_READ(definition)
CHECKED_READ(prev)

class DataDependence {
    static Tuple *__fastcall DD_SecondaryIVIncrementedProperly(Tuple *, Tuple *, Tuple **);
};

static __forceinline int BaseTypeMask(const TupleType &type)
{
    int mask = (1 << type.BaseType()) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int KindMask(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

Tuple *DataDependence::DD_SecondaryIVIncrementedProperly(Tuple *phi, Tuple *, Tuple **update)
{
    Tuple *add = 0;
    if (!BaseTypeMask(phi->type))
        return 0;
    for (Tuple *s = phi->src; s; s = s->next) {
        Tuple *link = s->ud_link;
        if (!link)
            continue;
        Tuple *store = link->prev;
        if (store && store->opcode == 0x510) {
            Tuple *operand = store->src;
            if (KindMask(operand->kind) && Read_definition(operand->sym) &&
                Read_definition(operand->sym)->opcode == 0x52c) {
                add = Read_definition(operand->sym);
                *update = store;
            }
        }
    }
    if (!add)
        return 0;
    Tuple *step = 0, *use = 0;
    for (Tuple *s = add->src; s; s = s->next) {
        if (s->kind == 7 && ((const IntConstant *)s)->value > 0)
            step = s;
        if (s->kind == 2 && s->ud_link && Read_prev(s->ud_link) == phi && Read_prev(s->ud_link))
            use = s;
    }
    if (!step || !use)
        return 0;
    return add;
}
