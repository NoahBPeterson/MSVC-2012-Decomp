// build: /O2 /Zc:wchar_t-
struct tagSYMBOL { tagSYMBOL *next; };
struct tagSYMTAB { tagSYMBOL *buckets[1024]; };
extern __declspec(thread) int tls_58d8;
extern __declspec(thread) tagSYMBOL *tls_58dc;
extern __declspec(thread) tagSYMTAB *tls_58e0;
__declspec(noreturn) void assert(const unsigned short *, int);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x1005f920 forced 0,2,3,4,5,7,8,9,10,11,12,14,1,6/13; reg result ebx; reg table esi
tagSYMBOL *foreach_ssr(tagSYMTAB *table, tagSYMBOL *previous)
{
    tagSYMBOL *result = 0;
    if (!previous) {
        tls_58d8 = -1;
        tls_58dc = 0;
        tls_58e0 = table;
    }
    if (tls_58dc != previous || tls_58e0 != table)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0x1873);
    if (previous && previous->next)
        result = tls_58dc = previous->next;
    else {
        ++tls_58d8;
        // Keep the first increment in memory and reload the index for the bucket.
        _ReadWriteBarrier();
        for (; tls_58d8 < 1024; ++tls_58d8) {
            _ReadWriteBarrier();
            if (table->buckets[tls_58d8]) {
                result = tls_58dc = table->buckets[tls_58d8];
                break;
            }
        }
    }
    return result;
}
