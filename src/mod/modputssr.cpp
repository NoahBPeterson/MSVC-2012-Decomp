// Enters a symbol in the current module's map of symbols, or in every module's when there is no current one.
#include "module.h"
#include "fesymbol.h"
#include "context.h"
#pragma pack(push, 1)
struct tagGLOBALREF;
#pragma pack(pop)
struct tagGLOBALREF { tagSYMBOL *definition; };
struct tagSSRMAP;
struct tagPCHFILELIST;
#include <string.h>
#pragma intrinsic(memset)
struct tagSSRMAP {
    tagSSRMAP *next;
    unsigned long l1Key, l2Key;
    static tagSSRMAP *NewMap(tagSYMBOL *, unsigned long);
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
tagSYMBOL *ModPutL2Ssr(tagSYMBOL *);
char *getmem(unsigned, unsigned);
template<class T> static __forceinline T *ListNew(int pool, T **freeList)
{
    T *item;
    if (freeList && *freeList) {
        item = *freeList;
        *freeList = item->next;
        memset(item, 0, sizeof(T));
    } else
        item = (T *)getmem(pool, sizeof(T));
    return item;
}
// @ 0x10120b50 forced 0,1,2,3,5,6,13,14,4,7,12,8,10,11,9
tagSYMBOL *ModPutSsr(tagSYMBOL *sym)
{
    unsigned long key = sym->key;
    sym->l1Key = key;
    if (tlsContext.module) {
        sym = ModPutL2Ssr(sym);
        if (sym->kind == 0xb)
            return sym;
        {
            unsigned bucket = key & 0x3ff;
            tagSSRMAP *entry = ListNew(4, &tlsContext.freeSsrMaps);
            entry->l1Key = key;
            entry->l2Key = sym->key;
            entry->next = tlsContext.module->ssrMap[bucket];
            tlsContext.module->ssrMap[bucket] = entry;
        }
    } else {
        int first = 1;
        for (tlsContext.module = ModListHead.value; tlsContext.module; tlsContext.module = tlsContext.module->next) {
            tlsContext.moduleName = tlsContext.module->context;
            if (first) {
                sym = ModPutSsr(sym);
                first = 0;
            } else
                tagSSRMAP::NewMap(sym, key);
        }
    }
    return sym;
}
