#include "block.h"
#include "func.h"
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(field_3c)

struct Handler { char field_0[0x34]; tagFUNC *func; };
struct Funclet { int field_0; Handler *handler; };
typedef void (*Visitor)(tagFUNC *, Tuple *, Tuple *);

// @ 0x10051150 forced 0,14,1,2,3,7,9,12,13,15,4,5,11,8,10,6
void GSVisitAllAppearancesFwd(tagFUNC *func, Tuple *context, Tuple *t, Visitor visit)
{
    for (; t; t = t->next) {
        unsigned char kind = t->kind;
        if (kind == 0x17 ||
            !(t->flags & TUPLE_IS_INSTR))
            continue;
        if (t->opcode == 0x579 &&
            ((Funclet *)Read_field_3c(t))->handler->func) {
            tagFUNC *nested = ((Funclet *)Read_field_3c(t))->handler->func;
            GSVisitAllAppearancesFwd(nested, context, nested->graph->first->first, visit);
        } else if (kind == 0x15 && t->opcode == 0x555) {
            GSVisitAllAppearancesFwd(func, context, t->inlineList, visit);
        } else if (t->opcode == 0x58d) {
            GSVisitAllAppearancesFwd(func, context, t->inlineList, visit);
        }
        visit(func, context, t);
    }
}
