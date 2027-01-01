#include "fesymbol.h"
#include "context.h"
#include "module.h"
struct tagFILEMAPLIST;
struct tagOBJMAPLIST;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;
extern AccessControlled<int, ValidateNoWorkerWrite> Fcvtcil;
tagILMAP *ModGetILMap(tagILMAP *, tagFILEMAPLIST *, tagOBJMAPLIST *, int);
void process_initil(tagILMAP *);
void SsrSortInitializerEvalOrder(tagSYMBOL *, tagSYMBOL *);

// @ 0x100fbc30 forced 0,6,1,3,4,5,7/2; speed off
void read_initil()
{
    for (tlsContext.module = ModListHead.value; tlsContext.module; tlsContext.module = tlsContext.module->next) {
        tlsContext.moduleName = tlsContext.module->context;
        if (Fcvtcil.value && !(tlsContext.module->flags388 & 2))
            continue;
        if (!(tlsContext.module->flags388 & 4))
            process_initil(ModGetILMap(&tlsContext.module->map_280, tlsContext.module->files, tlsContext.module->objects, 3));
    }
}

// @ 0x100f27e0 forced 0,1,2,15,3,4,11,12,13,14,5,6,7,8,10,9; reg link edx; copyprop L3#15 off; reg last ebx; reg tail edi; speed off
void SsrOrderInitializer()
{
    tagSYMBOL *first = 0, *tail = 0, *last = 0;
    if (!Eentry_list.value || (ModListHead.value->flags388 & 4) || (void *)ModListHead.value->initialized == last) // last supplies zero in EBX.
        return;
    tagSYMBOL **link = &Eentry_list.value;
    while (tagSYMBOL *sym = *link) {
        if (sym->flags & 0x400000) {
            *link = sym->next_80;
            if (*link)
                (*link)->prevLink = link;
            if (tail) {
                tail->next_80 = sym;
                sym->prevLink = &tail->next_80;
            } else {
                first = sym;
                sym->prevLink = &first;
            }
            tail = sym;
            tail->next_80 = 0;
        } else {
            link = &sym->next_80;
            last = sym;
        }
    }
    SsrSortInitializerEvalOrder(first, last);
}
