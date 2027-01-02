// Gathering the six priority lists into one array and sorting each list's run in place.
#include "ncollifetime.h"

char *getmem(unsigned pool, unsigned size);
int __cdecl NColColPriorityCompare(const void *a, const void *b);
extern "C" __declspec(dllimport) void __cdecl qsort(void *base, unsigned count,
                      unsigned size, int (__cdecl *compare)(const void *, const void *));

// @ 0x10185200 exact
tagNCOLLIFETIME **__fastcall NColSortAndOrderLists(tagNCOLLIFETIME **const lists, unsigned, unsigned count)
{
    tagNCOLLIFETIME **sorted = (tagNCOLLIFETIME **)getmem(8, count * 4 + 4);
    tagNCOLLIFETIME **out = sorted;
    tagNCOLLIFETIME **start = sorted;
    for (unsigned i = 0; i < 6; ++i) {
        tagNCOLLIFETIME *p = lists[i];
        while (p) {
            *out++ = p;
            p = p->next;
        }
        qsort(start, (unsigned)(out - start), 4, NColColPriorityCompare);
        start = out;
    }
    *out = 0;
    return sorted;
}
