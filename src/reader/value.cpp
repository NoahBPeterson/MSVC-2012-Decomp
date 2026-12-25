// Reading scalar values from the front end's tree.
#include "fleet/reader_s073.h"
#include <cstring>

// @ 0x101e25b0 exact
int RdrTopStackIsCall(tagTUPSTACK *s)
{
    Tuple *t = s->top;
    return t != 0 && t->kind == 0xe;
}

// @ 0x101e2080 exact
int RdrMemcmpValue(char *a, char *b, unsigned n)
{
    int r = memcmp(a, b, n);
    if (r < 0) r = -1;
    if (r > 0) r = 1;
    return r;
}

#pragma intrinsic(strlen, wcslen)                   // the original has both loops in place

// @ 0x101e1d70 exact
unsigned RdrArgStringLength(Tuple *t)
{
    char *p = (char *)t->field_24;
    void *x = *(void **)(p + 4);
    int wide = *(int *)((char *)x + 0x68) == 2;
    char *s = *(char **)((char *)x + 0x37);
    s = *(char **)(s + 4);
    s = *(char **)(s + 0xe);
    if (!wide)
        return strlen(s) + 1;
    return (wcslen((const wchar_t *)s) + 1) * sizeof(wchar_t);
}
