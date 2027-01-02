// Marks everything reachable from the initializers and the module's symbols as referenced, then frees the initializer reference lists.
#include "module.h"
#include "context.h"
#include "fesymbol.h"
struct tagGLOBALREF { tagSYMBOL *definition; };
struct tagSSRMAP;
struct tagPCHFILELIST;
struct tagSYMKEYLIST {
    tagSYMKEYLIST *next;
    unsigned long key;
};
struct tagSYMLISTOFKEYS {
    tagSYMLISTOFKEYS *next;
    tagSYMKEYLIST *keys;
    tagSYMBOL *sym;
};
struct tagL2REPLACEDSYMTAB { tagSYMBOL *buckets[512]; };
extern tagL2REPLACEDSYMTAB L2ReplacedSymtab;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerAccess;
extern AccessControlled<tagSYMLISTOFKEYS *, ValidateNoWorkerAccess> InitRefList;
extern AccessControlled<tagSYMLISTOFKEYS *, ValidateNoWorkerAccess> InitRefFreeList;
extern AccessControlled<tagSYMKEYLIST *, ValidateNoWorkerAccess> SymKeyFreeList;
void ModMarkSymKeyListAsReferenced(tagSYMKEYLIST *);
tagSYMBOL *ModForeachSsr(tagMOD *);
void ModDoTransitiveReferenceClosure(tagSYMBOL *, int);
void ModMarkExtEntryReferenced(tagSYMBOL *, int);
void ModMarkWeakEntryReferenced(tagSYMBOL *, int);
template<class T> void MscListFreeList(T *, T **);
// @ 0x10117740 forced 0,4,1,3,2,5,7,6,8,9,19,10,11,18,20,21,22,23,24,12,13,14,15,16,17; conv ?ModDoTransitiveReferenceClosure@@YIXPAUtagSYMBOL@@H@Z dead=1; conv ?ModMarkExtEntryReferenced@@YIXPAUtagSYMBOL@@H@Z dead=1
void ModTransitiveReferenceClosure()
{
    for (tagSYMLISTOFKEYS *l = InitRefList.value; l; l = l->next)
        if (l->sym->initState != 1)
            ModMarkSymKeyListAsReferenced(l->keys);
    ModForeachSsr(tlsContext.module);
    tagSYMBOL *sym;
    while ((sym = ModForeachSsr(0)) != 0)
        ModDoTransitiveReferenceClosure(sym, 0);
    for (int i = 0; i < 512; i++)
        for (sym = L2ReplacedSymtab.buckets[i]; sym; sym = sym->nextL2)
            if (sym->module == tlsContext.module && sym->kind == 4) {
                if ((sym->typeInfo & 0x8000) && (sym->flags5c & 0x20))
                    ModMarkExtEntryReferenced(sym, 0);
                else if ((sym->typeInfo & 0x10000) && (sym->flags36 & 1))
                    ModMarkWeakEntryReferenced(sym, 1);
            }
    if (InitRefList.value) {
        for (tagSYMLISTOFKEYS *l = InitRefList.value; l; l = l->next)
            MscListFreeList(l->keys, &SymKeyFreeList.value);
        MscListFreeList((tagSYMKEYLIST *)InitRefList.value, (tagSYMKEYLIST **)&InitRefFreeList.value);
        InitRefList.value = 0;
    }
}
