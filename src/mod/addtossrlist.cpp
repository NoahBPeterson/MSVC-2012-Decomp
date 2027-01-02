#include "symlist.h"
#include "fesymbol.h"
#include "accesscontrolled.h"
struct tagMOD;
template <class T> T *MscListNew(int pool, T **freeList);


extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> g_103e81b4;
extern AccessControlled<tagSYMLIST *, ValidateNoWorkerWrite> g_103e81ac;
extern AccessControlled<tagSYMLIST *, ValidateNoWorkerWrite> g_103e81a8;

// Remembers a function or variable of the module being read.
// @ 0x100f45d0 forced 0,1,3,4,2~
void ModAddToSsrList(tagSYMBOL *sym)
{
    if (sym->module == g_103e81b4.value && (sym->kind == 4 || sym->kind == 1)) {
        tagSYMLIST *entry = MscListNew(0x11, &g_103e81ac.value);
        entry->symbol = sym;
        entry->next = g_103e81a8.value;
        g_103e81a8.value = entry;
    }
}
