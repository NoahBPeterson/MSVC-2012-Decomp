// Analyzes the emitted globals of every module for buffer-overrun coloring.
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
struct _tag_NSYMLIST {
    unsigned count;
    tagSYMLIST *head;
    tagSYMLIST *tail;
    unsigned pool;
};
struct tagMOD {
    tagMOD *next;
    void *symtab;
    int field_8[4];
    tagSYMLIST *emitted;
};
struct ModState { tagMOD *module; void *symtab; };
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
void AnalyzeEmittedSymbol(tagSYMBOL *, _tag_NSYMLIST *);
// @ 0x101c3e70 forced frame align pad
void AnalyzeModuleEmitLists(_tag_NSYMLIST *list)
{
    tagMOD *saved = ((ModState &)tlsContext.module).module;
    for (((ModState &)tlsContext.module).module = ModListHead.value; ((ModState &)tlsContext.module).module; ((ModState &)tlsContext.module).module = ((ModState &)tlsContext.module).module->next) {
        ((ModState &)tlsContext.module).symtab = ((ModState &)tlsContext.module).module->symtab;
        for (tagSYMLIST *l = ((ModState &)tlsContext.module).module->emitted; l; l = l->next)
            AnalyzeEmittedSymbol(l->sym, list);
    }
    ((ModState &)tlsContext.module).module = saved;
}
