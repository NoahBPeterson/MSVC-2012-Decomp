#include "module.h"
#include "context.h"
#include "fesymbol.h"
struct Descriptor {
    void *entry;
    char field_4[16];
    signed char kind;
};
int is_entrypoint_helper(tagSYMBOL *, int);

// @ 0x101abda0 forced 0,13,14/1,2,3,4,5,6,7,8,9,10,11,12
int ModManagedGlobalDefIsNativeOnly(tagSYMBOL *s)
{
    unsigned flags = tlsContext.module->flags_398;
    if (!(flags & 2) || (flags & 1) || !(s->attributes & 0x8000) ||
        (s->attributes & 0x1e0) != 0xa0)
        return 0;
    if (s->descriptor && ((Descriptor *)s->descriptor)->kind >= 0 && ((Descriptor *)s->descriptor)->kind <= 5)
        return 0;
    if ((s->attributes & 0x400) ||
        ((s->flags & 12) == 12 && is_entrypoint_helper(s, 0)))
        return 0;
    if (s->field_92_int || ((Descriptor *)s->descriptor)->entry)
        return 0;
    unsigned high = *(volatile unsigned *)&s->flags_5c >> 16; // The flag is extracted from a full word load.
    return ~high & 1;
}
