#include "call_types.h"
#include "block.h"
char *getmem(unsigned, unsigned);

// @ 0x100fd290 exact
void ECGAddTemporaryVirtualCallee(tagCALLGRAPHNODE *caller, tagCALLGRAPHNODE *callee,
                                 tagSYMBOL *symbol, unsigned short site)
{
    TemporaryCallee *item = (TemporaryCallee *)getmem(41, sizeof(TemporaryCallee));
    item->node = callee;
    item->symbol = symbol;
    item->next = caller->sites[site - caller->firstSite].temporary;
    caller->sites[site - caller->firstSite].temporary = item;
}

// @ 0x1019f360 forced 0,4,1,2,3; order 2 2<1; order 2 9<8; order 2 16<15; shrinkwrap off
void ECGAllocateVirtualCalleeMap(tagFUNC *func)
{
    tagCALLGRAPHNODE *node = func->symbol->node;
    int count = node->endSite - node->firstSite;
    if (!count)
        return;
    tagVirtualCalleeMapEntry *map = (tagVirtualCalleeMapEntry *)getmem(5, count * sizeof(*map));
    VirtualCallSite *call = node->calls;
    node->sites = map;
    node->flags |= 4;
    for (; call; call = call->next) {
        node->sites[call->site - node->firstSite].type = call->type;
        node->sites[call->site - node->firstSite].symbol = call->symbol;
        node->sites[call->site - node->firstSite].offset = call->offset;
    }
}

// @ 0x10184810 forced 0,2,11,3,4,5,8,10,6,7,13,15,16,9,12,14,1; speed off
int ECGDontSelfDevirtualize(tagFUNC *func)
{
    tagCALLGRAPHNODE *node = func->symbol->node;
    if (node->endSite - node->firstSite > 3)
        return 0;
    unsigned count = 0;
    int seen = 0;
    for (Tuple *t = func->blocks->entry->first; t; t = t->next) {
        if (t->flags & 1) {
            if (++count > 30)
                return 0;
            if (t->kind == 0xe && (t->callFlags & 2) && seen)
                return 0;
            if (t->kind == 0x11)
                seen = 1;
        }
    }
    return 1;
}
