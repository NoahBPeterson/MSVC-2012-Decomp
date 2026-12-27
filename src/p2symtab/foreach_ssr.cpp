// build: /O2 /Zc:wchar_t-
#include "context.h"
struct tagSYMBOL { tagSYMBOL *next; };
struct tagSYMTAB { tagSYMBOL *buckets[1024]; };
__declspec(noreturn) void assert(const unsigned short *, int);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x1005f920 forced 0,2,3,4,5,7,8,9,10,11,12,14,1,6/13; reg result ebx; reg table esi
tagSYMBOL *foreach_ssr(tagSYMTAB *table, tagSYMBOL *previous)
{
    tagSYMBOL *result = 0;
    if (!previous) {
        tlsContext.symIndex = -1;
        tlsContext.symCur = 0;
        tlsContext.symTab = table;
    }
    if (tlsContext.symCur != previous || tlsContext.symTab != table)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0x1873);
    if (previous && previous->next)
        result = tlsContext.symCur = previous->next;
    else {
        ++tlsContext.symIndex;
        // Keep the first increment in memory and reload the index for the bucket.
        _ReadWriteBarrier();
        for (; tlsContext.symIndex < 1024; ++tlsContext.symIndex) {
            _ReadWriteBarrier();
            if (table->buckets[tlsContext.symIndex]) {
                result = tlsContext.symCur = table->buckets[tlsContext.symIndex];
                break;
            }
        }
    }
    return result;
}
