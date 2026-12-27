#include "tuple.h"
#include "context.h"

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
struct tagCALLGRAPHNODE;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    char field_24[0x10];
    unsigned char kind, subkind;
    char field_36[0x26];
    unsigned instantiationFlags;
    char field_60[0x2d];
    unsigned char flags_8d;
    char field_8e[0x1c];
    tagSYMBOL *original;
    unsigned flags_ae;
};
#pragma pack(pop)
struct tagFUNC { tagSYMBOL *symbol; };
struct tagMOD {
    char field_0[0x398];
    unsigned flags;
};
unsigned char MscAvoidGlobalRefetchingSym(tagSYM *);

// @ 0x100ceab0 forced 0,3/1,2
int MscCanReorderParams(tagSYMBOL *sym)
{
    if (PogoMasterFlag.value == 1 && (sym->flags_ae & 0x400))
        sym = sym->original;
    return !(sym->flags & 0x2440);
}

// @ 0x1014f220 forced 0,1,4,5,6/2,3~
int IsStringLiteral(tagSYMBOL *sym)
{
    return sym->kind == 1 && (sym->subkind == 0x25 ||
        (!sym->subkind && (sym->flags & 0x480) == 0x480));
}

// @ 0x1004eeb0 forced 0,1,5,6,2,3,4
int MscInitializerOptsAreAllowed(tagFUNC *func)
{
    return CGnodes.value && (func->symbol->flags_8d & 8) &&
        !(func->symbol->instantiationFlags & 0x400000) && !(tlsContext.module->flags & 1);
}

// @ 0x1009b080 forced 0,5,6/1,2,3,4
unsigned char MscAvoidGlobalRefetching(Tuple *t)
{
    if (tlsContext.module->flags & 0x4000) {
        if (t->kind == 2)
            return MscAvoidGlobalRefetchingSym(t->sym);
        if (t->kind == 6)
            return 1;
    }
    return 0;
}

#pragma pack(push, 4)
struct tagINTR_INFO {
    unsigned __int64 flags;
    char field_8[16];
};
#pragma pack(pop)
extern const tagINTR_INFO Intrin_attrs[];

// @ 0x10139c30 forced 0,1,3,4,2
int MscWantToCSEIntrin(Tuple *t)
{
    if (t->intrinNum == 0xba4 || !(Intrin_attrs[t->intrinNum].flags & 0x100000000ULL))
        return 1;
    return !Tuple::CallReferenceTooBigPasIndex(t);
}

// @ 0x1019d3d0 forced counts entry=1000 fill; speed off; swap 9
unsigned char MscShouldFillGapPartially(unsigned long offset, int align, int size, int fill)
{
    if (fill <= ((align - offset) & (align - 1))) {
        int mask = align - 1;
        int remaining = ((offset & mask) - offset - size - fill + align) & mask;
        if (remaining < (int)((align - offset) & mask))
            return 1;
    }
    return 0;
}
