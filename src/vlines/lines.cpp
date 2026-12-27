// build: /Zc:wchar_t-
// Translating virtual line numbers into physical ones, and the current file name.
#include "vlines.h"
#include <string.h>
#include "context.h"

// @ 0x101ee040 exact
unsigned long __fastcall LinSetFilename(tagFILELIST *file)
{
    ((const unsigned short * volatile&)tlsContext.fileName) = file->filename;
    ((volatile int &)tlsContext.tls_11550) = file->field_c;
    const unsigned short *p = ((const unsigned short * volatile&)tlsContext.fileName);
    const unsigned short *start = p + 1;
    while (*p++)
        ;
    unsigned long len = (unsigned long)(p - start);
    if (len < 0x104)
        return 0;
    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\vlines.c", 0x74);
}

// @ 0x101edfc0 forced shrinkwrap off
void __fastcall LinCloneLineMap(tagLINERANGE **outHead, tagLINERANGE **outTail)
{
    tagLINERANGE *prev = 0;
    tagLINERANGE *p = tlsContext.freeRanges;
    while (p) {
        tagLINERANGE *copy = (tagLINERANGE *)getmem(0, sizeof(tagLINERANGE));
        *copy = *p;
        if (prev) {
            copy->prev = prev;
            prev->next = copy;
        }
        if (p == tlsContext.freeRanges)
            *outHead = copy;
        if (p == tlsContext.firstRange)
            *outTail = copy;
        prev = copy;
        p = p->next;
    }
}
