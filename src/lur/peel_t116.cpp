// Copy just the guard and the two tuples delimiting it. Restore the original chain afterwards.
#include "lur.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct PeelSymbol {
    char field_0[0x18];
    Tuple *definition;
};

static __forceinline int HasDefinitionSlot(Tuple *src)
{
    unsigned mask = (1u << src->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10173250 forced 0,1,2,9,13,10,3,4,12,5,6,8,7,14,11; frame align pad; counts entry=1000 bi@33.0=0:0:0 fill; speed off; reg end ecx
Tuple *__fastcall LurCreatePeelGuard(tagBLOCK *block, Tuple **out)
{
    Tuple *anchor = block->last->prev->prev;
    Tuple *first = 0;
    Tuple *savedPrev; // Only restored for a nonempty detached list.
    Tuple *head = block->first;
    if (head->next != anchor) {
        _ReadWriteBarrier(); // The original rereads the link after the comparison.
        first = head->next;
        savedPrev = anchor->prev;
        for (Tuple *src = anchor->src; src; src = src->next) {
            if (HasDefinitionSlot(src)) {
                PeelSymbol *sym = (PeelSymbol *)src->sym;
                if (sym->definition) {
                    _ReadWriteBarrier(); // Keep the reload on the path that calls ChangeSDSUtoSDMU.
                    Tuple::ChangeSDSUtoSDMU(sym->definition);
                }
            }
        }
        block->first->next = anchor;
        anchor->prev = block->first;
    }
    Tuple *end = block->last;
    Tuple *saved = end->prev->next;
    end->prev->next = 0;
    Tuple *copy = Tuple::CopyUniqueList(block->first, 0);
    block->last->prev->next = saved;
    if (first) {
        block->first->next = first;
        anchor->prev = savedPrev;
    }
    Tuple *tail = copy;
    for (;;) {
        Tuple *next = tail->next;
        if (!next)
            break;
        tail = next;
    }
    *out = tail;
    return copy;
}
