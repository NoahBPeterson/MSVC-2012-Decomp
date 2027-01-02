#include "flowblocks.h"
#include "symbol.h"

struct tagHASHENTRY {
    int field_0, opcode, field_8;
    Tuple *src;
};

int GCPropogateInstrGCRefs(Tuple *);

// @ 0x1009c050 forced 0,1,2,8,9,3,4,5,7,16,17,19,20,6,10,11,12,13,15,18,14; reg changed esi; reg t edi
void GCPropogateGCRefs(tagFUNC *func)
{
    int forward = 1;
    int changed;
    do {
        changed = 0;
        if (forward) {
            for (Tuple *t = func->graph->first->marker; t; t = t->next)
                if (t->flags & TUPLE_IS_INSTR)
                    if (GCPropogateInstrGCRefs(t) || changed)
                        changed = 1;
        } else {
            for (Tuple *t = func->graph->last->last; t; t = t->prev)
                if (t->flags & TUPLE_IS_INSTR)
                    if (GCPropogateInstrGCRefs(t) || changed)
                        changed = 1;
        }
        if (forward)
            forward = 0;
        else
            forward = 1;
    } while (changed);
}

// @ 0x10111620 forced 0,1,15,2,3,4,5,6,7,8,9,10,13,14,11,12; cse L10#12 off; cse L12#8 off; speed off
unsigned char GCHashEntryIsInteriorPointer(tagHASHENTRY *entry)
{
    if (entry->opcode != 0x52c)
        return 0;
    Tuple *left = entry->src;
    Tuple *right = left->next;
    if (((1u << left->kind) & 6) && (left->sym->flags_a & 0x40))
        return 1;
    if (((1u << right->kind) & 6) && (right->sym->flags_a & 0x40))
        return 1;
    if (((1u << left->kind) & 6) && left->sym->field_1c_p && GCHashEntryIsInteriorPointer((tagHASHENTRY *)left->sym->field_1c_p))
        return 1;
    if (((1u << right->kind) & 6) && right->sym->field_1c_p && GCHashEntryIsInteriorPointer((tagHASHENTRY *)right->sym->field_1c_p))
        return 1;
    return 0;
}
