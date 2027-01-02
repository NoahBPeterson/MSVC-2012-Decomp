#include "mod.h"
#include "context.h"

// @ 0x10196480 forced 0,2,3,4,7,8,10,14,15,1,11,12,13~,5~,9,6
int ModKeepNewDef(tagSYMBOL *candidate, tagSYMBOL *current)
{
    unsigned char kind = candidate->kind;
    if ((kind == 1 && (candidate->typeInfo & 0x1e0) != 0x40) ||
        (kind == 4 && (candidate->typeInfo & 0x1e0) == 0xa0)) {
        if ((candidate->flags & 0x200000) && !(current->flags & 0x200000))
            return 1;
        if (current->kind == 4 && (current->typeInfo & 0x20000) && !(candidate->typeInfo & 0x20000))
            return 1;
    }
    if (candidate->flags & 0x20000) {
        if (candidate->type_1c > current->type_1c ||
            (candidate->type_1c == current->type_1c && !(current->flags & 0x20000)))
            return 1;
    }
    return 0;
}

struct tagSSRMAP {
    tagSSRMAP *next;
    unsigned long l1Key, l2Key;
    static tagSSRMAP *NewMap(tagSYMBOL *, unsigned long);
};

// @ 0x101ab490 forced conv ??$MscListNew@UtagSSRMAP@@@@YIPAUtagSSRMAP@@HPAPAU0@@Z dead=0
tagSSRMAP *tagSSRMAP::NewMap(tagSYMBOL *symbol, unsigned long key)
{
    unsigned bucket = key & 0x3ff;
    tagSSRMAP *entry = MscListNew(4, &tlsContext.freeSsrMaps);
    entry->l1Key = key;
    entry->l2Key = symbol->key;
    entry->next = tlsContext.module->ssrMap[bucket];
    tlsContext.module->ssrMap[bucket] = entry;
    return entry;
}
