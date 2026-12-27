// build: ltcg
// SsrAlignParam (p2symtab.obj). The callees' bodies stand in this file because the whole-program link knows which
// registers they leave alone: sym stays in ecx across both of them.
#include "symtab.h"
#include "context.h"

struct tagSYM {
    char field_0[12];
    tagSYM *base;
};
void SymChangeAlignment(tagSYM *, unsigned char);
void SsrChangeAlignment(tagSYMBOL *, unsigned char);

// As in mdmisc/paramalign.cpp.
#pragma pack(push, 1)
struct ParamType {
    char field_0[0x1c];
    unsigned long size;             // 0x1c
    char field_20[0x1b];
    unsigned flags;                 // 0x3b
};
#pragma pack(pop)
__declspec(noinline) unsigned long MdmParamAlignment(tagSYMBOL *sym)
{
    ParamType *param = (ParamType *)sym;
    unsigned type = param->flags & 0x1f;
    if (type == 13)
        return param->size;
    if (type > 16) {
        if (type <= 18)
            return param->size;
        if ((unsigned)(type - 20) <= 2)
            return 32;
    }
    return 8;
}

// As in p2symtab-accessors/attributes.cpp.
__declspec(noinline) tagSYM *SSGetBESym(tagSYMBOL *sym)
{
    FESYMMAP *map = &(*(FESYMMAP *)tlsContext.symbolMap);
    __assume(map != 0);
    FESYMMAP::MapEntry *entry = map->buckets[sym->hash & 0x3ff];
    while (entry && entry->sym != sym)
        entry = entry->next;
    return entry ? entry->beSym : 0;
}

static __forceinline unsigned char AlignmentLog(unsigned long size)
{
    unsigned count = 0;
    while (size >>= 1)
        ++count;
    return (unsigned char)count;
}

// @ 0x101173a0 forced 0,7,8,9,10/1,2,3,4,5,6,11
void SsrAlignParam(tagSYMBOL *sym)
{
    unsigned long size = MdmParamAlignment(sym);
    if (sym->flags42 & 0x20) {
        sym->alignmentLog2 = AlignmentLog(size);
        if (SSGetBESym(sym))
            SymChangeAlignment(SSGetBESym(sym)->base, AlignmentLog(size) + 1);
    } else {
        SsrChangeAlignment(sym, AlignmentLog(size));
    }
}
