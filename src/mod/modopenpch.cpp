class rwlock;
#include "fesymbol.h"
#include "accessors.h"
#include "context.h"
#include "module.h"
CHECKED_READ(name)
CHECKED_READ(module)
// Finds or opens the precompiled header a module uses and records it in the module.
#pragma pack(push, 1)
struct tagMOD;
struct tagGLOBALREF;
#pragma pack(pop)
struct tagGLOBALREF { tagSYMBOL *definition; };
struct tagSSRMAP;
struct tagPCHFILELIST;
#include <string.h>
struct tagPCHFILELIST {
    tagPCHFILELIST *next;
    unsigned short *name;
    tagILMAP map;
    unsigned short *path;
    int field_18;
    tagMOD *owner;
    unsigned short *ownerName;
    void *signature;
};
class rwlock;
extern rwlock *global_symtab_lock;
template <class T, rwlock *&Lock> class LockedAccess {
public:
    T value;
};
extern LockedAccess<tagPCHFILELIST *, global_symtab_lock> PchList;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
void *p2malloc(unsigned);
unsigned short *p2wcsdup(const unsigned short *);
int ModPchMatches(unsigned short *, char *, tagPCHFILELIST *);
tagILMAP *ModMapPch(tagPCHFILELIST *);
void __cdecl warning(unsigned, int, ...);
// @ 0x101b13d0 forced 0,3,4,11,12,13,15,16,17,18,1,5,6,7,2/8,9,10,14
void ModOpenPch(unsigned short *name, char *signature)
{
    for (tagPCHFILELIST *pch = PchList.value; pch; pch = pch->next) {
        if (ModPchMatches(name, signature, pch)) {
            tlsContext.module->pch = pch;
            if (tlsContext.module->flags388 & 0x40) {
                if (!pch->owner)
                    pch->owner = tlsContext.module;
                else
                    warning(1, 0x2d7, name, Read_module(&tlsContext)->name, pch->ownerName ? pch->ownerName : pch->owner->name);
            }
            return;
        }
    }
    tagPCHFILELIST *pch = (tagPCHFILELIST *)p2malloc(sizeof(tagPCHFILELIST));
    pch->name = pch->path = p2wcsdup(name);
    pch->next = 0;
    pch->owner = 0;
    pch->ownerName = 0;
    pch->signature = 0;
    pch->field_18 = 0;
    pch->map.field_0 = 0;
    pch->map.field_4 = 0;
    pch->map.field_8 = 0;
    tlsContext.module->pch = pch;
    if (!Ltcg.value)
        ModMapPch(pch);
    if (tlsContext.module->flags388 & 0x40) {
        pch->owner = tlsContext.module;
        pch->ownerName = p2wcsdup(Read_name(tlsContext.module));
    }
    if (signature) {
        pch->signature = p2malloc(8);
        memcpy_s(pch->signature, 8, signature, 8);
    }
    pch->next = PchList.value;
    PchList.value = pch;
}
