// build: /GS /Oi
#include <malloc.h>
#include <stdio.h>
#include <string.h>
struct tagSYMBOL {
    int field_0;
    char *name;
};
char *getmem(unsigned, unsigned);

// @ 0x10116f20 forced 0,1,2,3,4,6,7,8,9,5; reg capacity esi; reg name ebx
void RgnMdMakeSymName(tagSYMBOL *sym, const char *prefix, const char *suffix, int index)
{
    unsigned capacity = strlen(prefix) + strlen(suffix) + 10;
    char *name = (char *)_alloca(capacity);
    if (index)
        sprintf_s(name, capacity, "$%s$%d$%s", prefix, index - 1, suffix);
    else
        sprintf_s(name, capacity, "$%s$%s", prefix, suffix);
    unsigned size = strlen(name) + 1;
    char *copy = getmem(4, size);
    memcpy(copy, name, size);
    sym->name = copy;
}
