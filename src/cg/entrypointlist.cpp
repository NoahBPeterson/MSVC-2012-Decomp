#include "fesymbol.h"
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    tagSYMBOL *symbol;
};
struct tagCALLGRAPHNODELIST {
    tagCALLGRAPHNODELIST *next;
    tagCALLGRAPHNODE *node;
};

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagCALLGRAPHNODELIST *, ValidateNoWorkerWrite> CGEntryPoints;
class ValidateNoWorkerWrite;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
char *getmem(unsigned pool, unsigned size);

// Lists the functions that something outside the module can call.
// @ 0x101360b0 forced 0,4,1,3,2,5
void CgBuildEntryPointList()
{
    CGEntryPoints.value = 0;
    for (tagCALLGRAPHNODE *n = CGnodes.value; n; n = n->next)
        if (n->symbol->flags_20 & 0x2040) {
            tagCALLGRAPHNODELIST *entry = (tagCALLGRAPHNODELIST *)getmem(8, sizeof(tagCALLGRAPHNODELIST));
            entry->node = n;
            entry->next = CGEntryPoints.value;
            CGEntryPoints.value = entry;
        }
}
