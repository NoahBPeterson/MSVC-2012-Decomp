// build: /O2
// Empties one memory pool of this thread: the oversized blocks go back to the heap, the others to the list of freed
// pools.
#include <stdlib.h>
#include "context.h"

union _SLIST_HEADER;
class NoValidation;
template<class T, class V> class AccessControlled;
extern "C" __declspec(dllimport) void *__stdcall InterlockedPushEntrySList(void *list, void *entry);
enum tagMEMPOOL { POOL_0 };

struct pool {
    pool *next;
    unsigned size;
};
struct pool_header {
    pool *first;
    unsigned field_4, field_8, field_c, field_10;
};

struct MEMALLO {
    static AccessControlled<_SLIST_HEADER, NoValidation> FreedPools;
};

// @ 0x10065f50 forced counts entry=10 fill L11#1=20/1; copyprop L9#1 off; reg _prev$1 ecx
void freemem(tagMEMPOOL index)
{
    CContext *allocator = &tlsContext;
    __assume(allocator != 0);
    pool_header *header = &((pool_header *)allocator->pools)[index];
    pool *first = header->first;
    pool *p = first;
    pool *prev = 0;
    pool *next;
    for (; p; p = next) {
        next = p->next;
        if (p->size > 0xff8) {
            if (prev)
                prev->next = next;
            else
                first = next;
            free(p);
        } else {
            prev = p;
        }
    }
    if (prev) {
        while (first) {
            next = first->next;
            InterlockedPushEntrySList(&MEMALLO::FreedPools, first);
            first = next;
        }
    }
    header->first = 0;
    header->field_4 = header->field_8 = 0;
    header->field_c = header->field_10 = 0;
    ((unsigned *)allocator->firstFreeNode)[index] = 0;
    ((unsigned *)allocator->lastFreeNode)[index] = 0;
    ((unsigned *)allocator->freeVectors)[index] = 0;
}
