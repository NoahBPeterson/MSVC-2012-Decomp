#include "access.h"

extern "C" __declspec(dllimport) void *__stdcall InterlockedPopEntrySList(void *head);
union _SLIST_HEADER { unsigned __int64 Alignment; };
struct pool {
    pool *next;
    unsigned size;
};
void *p2malloc(unsigned size);
class MEMALLO {
public:
    static AccessControlled<_SLIST_HEADER, NoValidation> FreedPools;        // pools that are not in use
    static pool *GetPool();
};

// A pool of 4 KB, a freed one when there is one.
// @ 0x10109380 forced 0,2,1
pool *MEMALLO::GetPool()
{
    pool *p = (pool *)InterlockedPopEntrySList(&MEMALLO::FreedPools);
    if (!p) {
        p = (pool *)p2malloc(0x1000);
        p->size = 0x1000 - sizeof(pool);
    }
    return p;
}
