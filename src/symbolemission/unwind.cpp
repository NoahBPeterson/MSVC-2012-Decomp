#include "emission.h"
#include "context.h"
void UWEmitRecursiveUnwindInfo(tagWRAPRGN *);

// @ 0x1011a740 forced 0,1,2,3,4,5,7,8,9,10,11,12,13,14,15,16,6,17,18,19
void SymbolEmission::CreateEHTables(tagFUNC *root)
{
    tagFUNC *saved = tlsContext.func;
    HandlerList *entry = (HandlerList *)root->states;
    tagFUNC *func = root;
    do {
        tlsContext.func = func;
        for (RegionList *p = (RegionList *)func->regions_bc_regionlist; p; p = p->next)
            UWEmitRecursiveUnwindInfo(p->region);
        do {
            if (func == root)
                func = 0;
            else
                entry = entry->next;
            if (tlsContext.managed || !entry)
                break;
            int kind = entry->handler->kind;
            if (kind == 7 || kind == 8 || kind == 6 || kind == 5)
                break;
        } while (true);
        func = entry && !tlsContext.managed ? entry->handler->func : 0;
    } while (func);
    tlsContext.func = saved;
}
