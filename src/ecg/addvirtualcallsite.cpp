#include "callgraph.h"
struct tagSYMBOL;
struct tagRICHTYPE {
    unsigned id;
};
#pragma pack(push, 2)
struct tagVirtualCalleeMapEntry {
    tagVirtualCalleeMapEntry *next;
    unsigned type;
    long offset;
    tagSYMBOL *symbol;
    unsigned short site;
};
#pragma pack(pop)
char *getmem(unsigned pool, unsigned size);

// Remembers a virtual call of a function: the type, the offset in its table and the call site.
// @ 0x101a47f0 forced 0,1,3,2
void ECGAddVirtualCallSite(tagCALLGRAPHNODE *node, tagRICHTYPE *type, long offset, tagSYMBOL *symbol, unsigned short site)
{
    tagVirtualCalleeMapEntry *call = (tagVirtualCalleeMapEntry *)getmem(0x13, sizeof(tagVirtualCalleeMapEntry));
    call->type = type ? type->id : 0;
    call->offset = offset;
    call->symbol = symbol;
    call->site = site;
    call->next = node->virtualCalls;
    node->virtualCalls = call;
}
