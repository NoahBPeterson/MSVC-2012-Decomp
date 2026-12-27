// build: /Oi
#include "mod.h"
#include <string.h>
#include "context.h"

struct tagSYMKEYLIST {
    tagSYMKEYLIST *next;
    unsigned long key;
};
struct tagL2REPLACEDSYMTAB { tagSYMBOL *buckets[512]; };
extern tagL2REPLACEDSYMTAB L2ReplacedSymtab;
tagSYMBOL *symlook(unsigned long, tagMOD *);
tagSYMBOL *WvmLoGetFuncDescrSym(tagSYMBOL *, unsigned char);
void ModCheckReplacedSymtabReferences(tagSYMBOL *, unsigned short);

// @ 0x10114ed0 forced 0,1,2,3,9,10,11,4,5/6,7,8; shrinkwrap off
void ModMarkSymKeyListAsReferenced(tagSYMKEYLIST *keys)
{
    for (; keys; keys = keys->next) {
        tagSYMBOL *sym = symlook(keys->key, tlsContext.module);
        if (sym) {
            if (sym->kind == 4 && (sym->typeInfo & 0x1e0) == 0x80) {
                unsigned flags = tlsContext.module->flags398;
                if ((flags & 2) && ((flags & 1) || !(sym->typeInfo & 0x120000)))
                    ModCheckReplacedSymtabReferences(WvmLoGetFuncDescrSym(sym, 0), 1);
            }
            ModCheckReplacedSymtabReferences(sym, 1);
        }
    }
}

// @ 0x101162b0 forced 0,4,5,2,6,17,18,7,8,9,10,11,12,13,14,16,20,21,1,19,3,15
tagSYMBOL *ModGetReplacedSymbol(tagSYMBOL *sym)
{
    unsigned char kind = sym->kind;
    if (kind == 1) {
        if ((sym->typeInfo & 0x1e0) == 0x80)
            return 0;
    } else if (kind == 4 && (sym->typeInfo & 0x1e0) == 0x60) {
        return 0;
    }
    unsigned long key = sym->key;
    for (tagSYMBOL *p = L2ReplacedSymtab.buckets[key & 511]; p; p = p->nextL2) {
        if (p->kind == kind && p->key == key && !strcmp(p->name, sym->name))
            return p;
    }
    return 0;
}
