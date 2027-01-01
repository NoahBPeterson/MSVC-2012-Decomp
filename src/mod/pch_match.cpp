// build: /GS /Zc:wchar_t-
#include <string.h>
#include "accessors.h"
#include "module.h"

struct tagPCHFILELIST {
    tagPCHFILELIST *next;
    unsigned short *name;
    char field_8[0x1c];
    char *signature;
};
tagILMAP *ModGetPchData(tagMOD *);
void nread(tagILMAP *, int, char *);
__declspec(noreturn) void __cdecl fatal(int, ...);
#pragma intrinsic(wcscmp)

CHECKED_READ(signature)

// @ 0x101b14e0 forced 0,1,2,3,4,5,7,8,9,10,11,13,6,12
int ModPchMatches(unsigned short *name, char *signature, tagPCHFILELIST *pch)
{
    if (wcscmp(name, pch->name))
        return 0;
    // A local, then the checked read: without them c2 tests the stored signature first.
    int noSignature = !signature;
    if (noSignature != !Read_signature(pch) || (signature && memcmp(pch->signature, signature, 8)))
        return 0;
    return 1;
}

// @ 0x1012ccf0 forced 0,2/1; frame align pad
void ModCheckPchTimestamp(tagMOD *module)
{
    tagPCHFILELIST *pch = module->pch;
    tagILMAP *map = ModGetPchData(module);
    map->cursor = map->start + module->timestampOffset;
    char timestamp[8];
    nread(map, sizeof(timestamp), timestamp);
    if (memcmp(&module->field_2b4, timestamp, sizeof(timestamp)))
        fatal(0x17e, pch->name, module->name);
}
