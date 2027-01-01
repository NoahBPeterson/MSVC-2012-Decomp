// Prints the initial values of the symbols in a list, each in the module it belongs to.
#include "fesymbol.h"
#include "context.h"
struct tagMOD;
struct initil;
#pragma pack(push, 1)
#pragma pack(pop)
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *sym;
};
struct tagMOD {
    char field_0[0x394];
    unsigned char flags;
};
struct tagListFuncTable {
    void *field_0[4];
    void (*printInit)(initil *);
};
tagSYMBOL *LiPrintSegEnd(tagSYMBOL *);

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e7f64;
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
// @ 0x100f43f0 forced 0,11,1/2,3,4,5,6,7,8,9,10
void LiPrintInitSyms(tagSYMLIST *list)
{
    tagMOD *saved = tlsContext.module;
    if (g_103e7f64.value) {
        tlsContext.sourceLine = 0;
        for (; list; list = list->next) {
            tlsContext.module = list->sym->mod;
            if (!Ltcg.value || (tlsContext.module->flags & 1))
                tlsContext.tls_98a4->printInit(list->sym->init);
        }
        if (tlsContext.module && (tlsContext.module->flags & 1))
            tlsContext.segment = LiPrintSegEnd(tlsContext.segment);
        tlsContext.module = saved;
    }
}
