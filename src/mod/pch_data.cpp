// build: /Zc:wchar_t- /Ob1
#include "context.h"
struct tagFILEMAPLIST;
struct tagOBJMAPLIST;
struct tagMOD;
struct tagILMAP {
    char *cursor, *start;
    unsigned size;
};
struct tagPCHFILELIST {
    tagPCHFILELIST *next;
    unsigned short *name;
    tagILMAP map;
    unsigned short *path;
    int field_18;
    tagMOD *module;
    int field_20;
    char *signature;
};
struct tagMOD {
    char field_0[8];
    unsigned short *name;
    char field_c[0x248];
    tagFILEMAPLIST *file;
    tagOBJMAPLIST *object;
    char field_25c[0x48];
    tagILMAP map;
    tagPCHFILELIST *pch;
    char timestamp[8];
    unsigned timestampOffset;
};
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
void ModPchAdjustPath(tagPCHFILELIST *);
void ilmap_open(unsigned short *, unsigned short *, tagILMAP *);
__declspec(noreturn) void ilmap_error(unsigned short *, unsigned);
void *LtcgMapFile(unsigned short *, unsigned long, unsigned long, unsigned *, int);
tagILMAP *ModGetILMap(tagILMAP *, tagFILEMAPLIST *, tagOBJMAPLIST *, int);

// @ 0x101b1550 forced 0,3,4/1,2
tagILMAP *ModMapPch(tagPCHFILELIST *pch)
{
    ModPchAdjustPath(pch);
    if (Ltcg.value) {
        pch->map.cursor = pch->map.start = (char *)LtcgMapFile(pch->path, 0, 0, &pch->map.size, 1);
        if (!pch->map.start)
            ilmap_error(pch->path, GetLastError());
    } else {
        ilmap_open(pch->path, L"", &pch->map);
    }
    return &pch->map;
}

// @ 0x100fb190 forced 0,2,3,5,1,4; frame align pad
tagILMAP *ModGetPchData(tagMOD *module)
{
    tagPCHFILELIST *pch = module->pch;
    if (pch->map.start)
        return &pch->map;
    if (pch->module) {
        tagMOD *owner = pch->module;
        tagMOD *saved = tlsContext.module;
        tlsContext.module = owner;
        tagILMAP *map = ModGetILMap(&owner->map, owner->file, owner->object, 7);
        tlsContext.module = saved;
        return map;
    }
    return ModMapPch(pch);
}
