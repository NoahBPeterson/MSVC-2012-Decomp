// Closes and frees every precompiled header, then drops the mapped files that are not kept for code generation.
#include "context.h"
#pragma pack(push, 1)
struct tagMOD;
struct tagGLOBALREF;
struct tagSYMBOL {
    tagSYMBOL *nextL2;
    unsigned short *name;           // 0x4
    tagMOD *module;                 // 0x8
    int field_c;
    int field_10;
    unsigned long l1Key;            // 0x14
    int field_18;
    int type;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24;
    unsigned long key;              // 0x28
    int field_2c[2];
    unsigned char kind;             // 0x34: 1 managed, 4 native
    unsigned char field_35;
    unsigned char flags36;          // 0x36
    unsigned char field_37[4];
    unsigned typeInfo;              // 0x3b
    unsigned char field_3f[0x15];
    tagGLOBALREF *globalRef;        // 0x54
    unsigned char field_58[4];
    unsigned char flags5c;          // 0x5c
    unsigned short refCount;        // 0x5d
};
#pragma pack(pop)
struct tagGLOBALREF { tagSYMBOL *definition; };
struct tagSSRMAP;
struct tagPCHFILELIST;
struct tagMOD {
    tagMOD *next;
    void *field_4;
    unsigned short *name;           // 0x8
    tagSSRMAP **ssrMap;             // 0xc
    char field_10[0x250 - 0x10];
    int field_250;
    int field_254, field_258;
    int field_25c, field_260, field_264;
    int field_268, field_26c, field_270;
    int field_274, field_278, field_27c;
    int field_280, field_284, field_288;
    int field_28c, field_290, field_294;
    int field_298, field_29c, field_2a0;
    int field_2a4, field_2a8, field_2ac;
    tagPCHFILELIST *pch;            // 0x2b0
    char field_2b4[0x388 - 0x2b4];
    unsigned flags388;              // 0x388
    char field_38c[0x398 - 0x38c];
    unsigned flags398;              // 0x398
    char field_39c[0x3b0 - 0x39c];
};
#include <stdlib.h>
struct tagILMAP { int field_0, field_4, field_8; };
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
