// build: ltcg /Ob1 /Oi
#include "fesymbol.h"
#include <string.h>

char *getmem(unsigned, unsigned);
// As in memallo/pool_cleanup.cpp, the last argument is unused in the linked image.
char *pstrconcatdup(const char *left, const char *right, int)
{
    unsigned a = strlen(left);
    unsigned b = strlen(right);
    char *result = getmem(4, a + b + 1);
    memcpy(result, left, a);
    memcpy(result + a, right, b + 1);
    return result;
}

// @ 0x100ee420 forced 0,1,5,2,3,4
char *add_sect_completer(tagSYMBOL *seg, char *suffix)
{
    const char *split = strchr(seg->name, '$');
    if (!split)
        return pstrconcatdup(seg->name, suffix, 4);
    unsigned prefix = split - seg->name;
    unsigned size = prefix + 1 + strlen(suffix);
    char *name = getmem(4, size);
    strncpy_s(name, size, seg->name, prefix);
    strcpy_s(name + prefix, size - prefix, suffix);
    return name;
}
