// build: /Oi /Ob1
#include "mod.h"
#include <string.h>

struct tagL2REPLACEDSYMTAB {
    tagSYMBOL *buckets[0x4000];
};
extern tagL2REPLACEDSYMTAB L2ReplacedSymtab;

// @ 0x101162b0 open 94% layout: block order follows the profile (cold return-0 blocks and loop step placed differently); logic is the same
tagSYMBOL *__fastcall ModGetReplacedSymbol(tagSYMBOL *sym)
{
    unsigned char kind = sym->kind;
    if (kind == 1) {
        if ((sym->typeInfo & 0x1e0) == 0x80)
            return 0;
    } else if (kind == 4) {
        if ((sym->typeInfo & 0x1e0) == 0x60)
            return 0;
    }
    unsigned long key = sym->key;
    tagSYMBOL *p = L2ReplacedSymtab.buckets[key & 0x1ff];
    while (p) {
        if (p->kind == kind && p->key == key && !strcmp(p->name, sym->name))
            return p;
        p = p->nextL2;
    }
    return 0;
}
