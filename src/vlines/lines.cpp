// build: /Zc:wchar_t-
// Translating virtual line numbers into physical ones, and the current file name.
#include "vlines.h"
#include <string.h>

// @ 0x101ee040 exact
unsigned long __fastcall LinSetFilename(tagFILELIST *file)
{
    tls_1154c = file->filename;
    tls_11550 = file->field_c;
    const unsigned short *p = tls_1154c;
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
    tagLINERANGE *p = tls_11538;
    while (p) {
        tagLINERANGE *copy = (tagLINERANGE *)getmem(0, sizeof(tagLINERANGE));
        *copy = *p;
        if (prev) {
            copy->prev = prev;
            prev->next = copy;
        }
        if (p == tls_11538)
            *outHead = copy;
        if (p == tls_1153c)
            *outTail = copy;
        prev = copy;
        p = p->next;
    }
}
