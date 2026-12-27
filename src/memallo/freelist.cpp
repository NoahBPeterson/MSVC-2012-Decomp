#include "access.h"

extern "C" __declspec(dllimport) void *__stdcall InterlockedPushEntrySList(void *head, void *entry);
union _SLIST_HEADER { unsigned __int64 Alignment; };
struct pool {
    pool *next;
};
class MEMALLO {
public:
    static AccessControlled<_SLIST_HEADER, NoValidation> FreedPools;        // pools that are not in use
    static void FreePoolList(pool *first, pool *last);
};

// Hands every pool of the list back to the list of freed pools. `last` is not used.
// @ 0x10197360 exact
void MEMALLO::FreePoolList(pool *first, pool *)
{
    while (first) {
        pool *next = first->next;
        InterlockedPushEntrySList(&MEMALLO::FreedPools, first);
        first = next;
    }
}
