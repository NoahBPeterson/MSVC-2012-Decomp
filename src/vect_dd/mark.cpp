#include "sym.h"

class DataDependence {
    static void DD_MarkNewCoeff(Tuple *, Tuple *);
};

// @ 0x101ad880 forced 0,6,7,1,2,3,4,5; speed off
void DataDependence::DD_MarkNewCoeff(Tuple *operand, Tuple *expr)
{
    if ((1u << operand->kind) & 6) {
        Tuple *def = operand->sym->definition;
        if (def) {
            *(unsigned char *)&def->field_24 = 1;
            // The original still walks the source list, but does no work per source.
            for (Tuple *src = def->src; src; src = src->next) {
            }
            return;
        }
    }
    *(unsigned char *)&expr->field_24 = 1;
}
