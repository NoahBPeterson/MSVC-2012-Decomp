// @ 0x101661d0 open 100% regalloc: add and store use ESI and EDI in the opposite order, and EDI is saved later
// DataDependence::DD_SecondaryIVIncrementedProperly: the secondary induction variable's
// increment is proper when the phi has a positive step and a use in the same addition.
#include "vect.h"

struct tagSYM {
    char field_0[0x18];
    Tuple *volatile definition;
};

// A kind-7 operand holds a signed 64-bit step in the two words at 0x28.
struct IntConstant {
    char field_0[0x28];
    __int64 value;
};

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
    if (!BaseTypeMask(phi->type))
        return 0;
    Tuple *add = 0;
    for (Tuple *s = phi->src; s; s = s->next) {
        Tuple *store = s->ud_link ? s->ud_link->prev : 0;
        if (store && store->opcode == 0x510) {
            Tuple *operand = store->src;
            if (KindMask(operand->kind) && operand->sym->definition &&
                operand->sym->definition->opcode == 0x52c) {
                add = operand->sym->definition;
                *update = store;
            }
        }
    }
    if (!add)
        return 0;
    Tuple *step = 0, *use = 0;
    for (Tuple *s = add->src; s; s = s->next) {
        if (s->kind == 7) {
            if (((const IntConstant *)s)->value > 0)
                step = s;
        } else if (s->kind == 2 && s->ud_link && s->ud_link->prev == phi && s->ud_link->prev)
            use = s;
    }
    return step && use ? add : 0;
}
