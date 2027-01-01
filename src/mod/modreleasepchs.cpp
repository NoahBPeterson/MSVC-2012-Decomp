// Closes and frees every precompiled header, then drops the mapped files that are not kept for code generation.
#include "fesymbol.h"
#include "context.h"
class rwlock;
#include "module.h"
struct tagGLOBALREF { tagSYMBOL *definition; };
struct tagSSRMAP;
struct tagPCHFILELIST;
#include <stdlib.h>
struct tagPCHFILELIST {
    tagPCHFILELIST *next;
    unsigned short *name;
    tagILMAP map;
    unsigned short *path;
    int field_18;
    void *field_1c;
    unsigned short *field_20;
    void *signature;
};
struct tagFILEMAPLIST {
    tagFILEMAPLIST *next;
    tagFILEMAPLIST *previous;
    void *name;
    int field_c[4];
    unsigned flags;
};
class rwlock;
extern rwlock *global_symtab_lock;
template <class T, rwlock *&Lock> class LockedAccess {
public:
    T value;
};
extern LockedAccess<tagPCHFILELIST *, global_symtab_lock> PchList;
extern LockedAccess<tagFILEMAPLIST *, global_symtab_lock> FileMapList;
extern LockedAccess<tagFILEMAPLIST *, global_symtab_lock> FileMapListEnd;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
void ilmap_close(tagILMAP *);
int LtcgUnmapAFile(tagFILEMAPLIST *);
// @ 0x100fb370 forced 0,9,10,22,11,21,12,14,15,17,18,19,20,16,1,2,3,5,6,8,4,7/13
void ModReleasePchs()
{
    tagPCHFILELIST *pch = PchList.value;
    while (pch) {
        if (!Ltcg.value)
            ilmap_close(&pch->map);
        tagPCHFILELIST *done = pch;
        pch = pch->next;
        free(done->name);
        if (done->field_20)
            free(done->field_20);
        if (done->path && done->path != done->name)
            free(done->path);
        free(done);
    }
    if (Ltcg.value) {
        tagFILEMAPLIST *last = 0;
        for (tagFILEMAPLIST *f = FileMapList.value; f;) {
            tagFILEMAPLIST *next = f->next;
            if (f->flags & 0x1000000) {
                LtcgUnmapAFile(f);
                free(f->name);
                free(f);
            } else {
                f->next = 0;
                f->previous = last;
                if (last)
                    last->next = f;
                else
                    FileMapList.value = f;
                last = f;
            }
            f = next;
        }
        if (last)
            FileMapListEnd.value = last;
        else {
            FileMapListEnd.value = 0;
            FileMapList.value = 0;
        }
    }
    PchList.value = 0;
}
