// build: /O2
// Gives zeroed memory from one pool of this thread, taking a new block when the current ones are full.
#include <stdlib.h>
#include "context.h"
#include "access.h"
struct pool_block {
    pool_block *next;
    unsigned size;
};
struct pool_header {
    pool_block *blocks;
    char *next;
    unsigned left;
    char *spare;
    unsigned spareLeft;
};
union _SLIST_HEADER { unsigned __int64 Alignment; };
struct MEMALLO {
    static AccessControlled<_SLIST_HEADER, NoValidation> FreedPools;        // pools that are not in use
};
extern "C" __declspec(dllimport) void *__stdcall InterlockedPushEntrySList(void *list, void *entry);
extern "C" __declspec(dllimport) void *__stdcall InterlockedPopEntrySList(void *list);
#include <string.h>
void *p2malloc(unsigned size);
__declspec(noreturn) void __cdecl fatal(int, ...);
// @ 0x10128440 forced 0,2,3,4,11,13,15,16,17,1,5,7,8,10,9,12,14,6; frame align on; reg t254 edx; reg t253 edx; reg t267 eax; reg t268 eax
char *getmem(unsigned pool, unsigned size)
{
    CContext *m = &tlsContext;
    __assume(m != 0);
    pool_header *h = &((pool_header *)m->pools)[pool];
    size = (size + 7) & ~7u;
    if (size <= h->spareLeft) {
        char *p = h->spare;
        h->spare = p + size;
        h->spareLeft -= size;
        return p;
    }
    if (size <= h->left) {
        char *p = h->next;
        h->next = p + size;
        h->left -= size;
        return p;
    }
    if (size > 0xff8) {
        pool_block *b = (pool_block *)malloc(size + 8);
        if (!b)
            fatal(2);
        if (h->blocks) {
            b->next = h->blocks->next;
            h->blocks->next = b;
            h->spareLeft = 0;
        } else {
            h->blocks = b;
            b->next = 0;
            h->left = 0;
        }
        b->size = size;
        b++;
        memset(b, 0, size & ~3u);
        return (char *)b;
    }
    pool_block *b = (pool_block *)InterlockedPopEntrySList(&MEMALLO::FreedPools);
    if (!b) {
        b = (pool_block *)p2malloc(0x1000);
        b->size = 0xff8;
    }
    char *data = (char *)(b + 1);
    if (0xff8 - size < h->left) {
        b->next = h->blocks->next;
        h->blocks->next = b;
        h->spareLeft = b->size - size;
        memset(data, 0, b->size & ~3u);
        h->spare = data + size;
        return data;
    }
    b->next = h->blocks;
    h->spareLeft = h->left;
    h->spare = h->next;
    h->blocks = b;
    h->next = data;
    h->left = b->size - size;
    memset(data, 0, b->size & ~3u);
    h->next += size;
    return data;
}
