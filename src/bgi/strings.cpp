// String helpers.
// build: /Oi- ltcg
#include "fleet/bgi_s028.h"

extern "C" int __cdecl memcmp(const void *a, const void *b, unsigned n);

// @ 0x101c6fd0 forced 0,2,3,4,5,6,1
int HasVaAListName(tagSYM *sym)
{
    tagSYMBOL *s = sym->field_4;
    if (!s)
        return 0;
    char *name = (char *)s->field_4;
    if (!name)
        return 0;
    return memcmp(name, "va_alist", 9) == 0 || memcmp(name, "_va_alist", 10) == 0;
}
