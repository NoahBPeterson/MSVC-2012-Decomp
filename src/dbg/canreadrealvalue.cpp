// Whether the values computed bottom-up may be read for this function.
#include "bottomup.h"
#include <symtab.h>
#include <stddef.h>
#include "context.h"
struct tagCALLGRAPHNODE;
class MTDependencyGraph { public: char field_0[8]; unsigned char field_8; };
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<MTDependencyGraph *, ValidateNoWorkerWrite> g_MTDependencyGraph;
struct FunctionInfo {
    int field_0;
    tagSYMBOL *symbol;
    char field_8[0x48];
    BottomUpInformation bottomUp;
};

static __forceinline FESYMMAP::MapEntry *Lookup(tagSYMBOL *sym)
{
    FESYMMAP::MapEntry *entry = (*(FESYMMAP *)tlsContext.symbolMap).buckets[sym->hash & 0x3ff];
    if (!entry)
        return 0;
    do {
        if (entry->sym == sym)
            break;
        entry = entry->next;
    } while (entry);
    return entry;
}

static __forceinline int GetIsBottomUpSafe(tagSYMBOL *sym) { FESYMMAP::MapEntry *entry = Lookup(sym); return entry ? entry->isBottomUpSafe : 0; }
// @ 0x1010ae90 forced 0,1,2,3,4,5,6,7,10,11,12,8,9,13,14; speed on
bool BottomUpInformation::CanReadRealValue()
{
    if (!CGnodes.value || tlsContext.tls_dd00)
        return false;
    FunctionInfo *info = (FunctionInfo *)((char *)this - offsetof(FunctionInfo, bottomUp));
    tagSYMBOL *sym = info->symbol;
    CContext *state = &tlsContext;
    if (!state || !state->tls_6ec ||
        (g_MTDependencyGraph.value->field_8 && (tlsContext.funcSymbol->flags & 0x400000)) || GetIsBottomUpSafe(sym))
        return true;
    return false;
}
