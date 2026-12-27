#include "accessors.h"
#include "context.h"
CHECKED_READ(name)
CHECKED_READ(module)
// Finds or opens the precompiled header a module uses and records it in the module.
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
    union {
        unsigned typeInfo;          // 0x3b
        struct {
            unsigned : 5;
            unsigned category : 4;  // bits 5-8
            unsigned : 6;
            unsigned isExtEntry : 1; // bit 15
            unsigned isWeak : 1;    // bit 16
            unsigned : 15;
        } info;
    };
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
#include <string.h>
struct tagILMAP { int field_0, field_4, field_8; };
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
