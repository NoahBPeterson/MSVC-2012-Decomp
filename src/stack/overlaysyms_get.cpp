// build: /O2
// Find the symbols overlaid on a stack location (stack.obj).
#include "symbol.h"
#include "context.h"


struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYM *sym;
};

struct Overlay {                               // a piece of the frame and the symbols that share it
    int start;
    int length;
    tagSYMLIST *symbols;
    Overlay *next;
};

// @ 0x100914e0 forced 0,2,3,4,5,9,12,13,6,7,11,8,10,1; reg _variable ebx; reg _begin esi; reg _size edi; reg _range eax; reg _entry ecx; reg t218 ecx; reg t219 ecx; reg t220 edx
tagSYMLIST *StkGetOverlayedSyms(tagSYM *sym)
{
    tagSYM *variable = sym->owner_sym;
    int begin = variable->kind == 3 ? variable->offset_2c : variable->location->stackOffset_18;
    int size = variable->size;
    for (Overlay *range = tlsContext.tls_11500; range; range = range->next) {
        if (begin < range->start + range->length && range->start < begin + size) {
            for (tagSYMLIST *entry = range->symbols; entry; entry = entry->next) {
                if (entry->sym == variable)
                    return range->symbols;
            }
        }
    }
    return 0;
}
