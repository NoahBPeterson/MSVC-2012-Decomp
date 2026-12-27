// build: ltcg
// Allocation of an automatic, including the unsafe-local and address-taken paths.
#include "context.h"
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[4];
    void *field_4;
    char field_8[0x10];
    long offset, size;
    unsigned flags, field_24, hash;
    char field_2c[8];
    unsigned char kind;
    char field_35[6];
    unsigned baseType;
    char field_3f;
    unsigned char alignment, field_41, flags42;
};
#pragma pack(pop)

struct tagSYM {
    unsigned type;
    tagSYMBOL *symbol;
    unsigned char kind, flags, field_a, field_b;
    tagSYM *equiv;
    char field_10[0x14];
    long size;
};

#include "tuple.h"

struct Block {
    char field_0[0x1c];
    Tuple *marker;
};
struct Graph { Block *first; };
struct tagFUNC {
    char field_0[8];
    Graph *graph;
    char field_c[0x3c];
    unsigned lineBase;
    long stackAlignment;
    char field_50[0xc];
    unsigned char frameFlags;
    char field_5d[0x87];
    unsigned flags;
};

struct tagMOD {
    char field_0[0x398];
    unsigned flags;
};
struct _tag_NSYMLIST { unsigned field_0, field_4; };
struct MapEntry {
    MapEntry *next;
    tagSYMBOL *symbol;
    tagSYM *beSym;
};

// The original keeps the symbol in ecx across consecutive lookups.
__declspec(noinline) tagSYM *SSGetBESym(tagSYMBOL *symbol)
{
    MapEntry *entry = ((MapEntry **)tlsContext.symbolMap)[symbol->hash & 0x3ff];
    while (entry && entry->symbol != symbol)
        entry = entry->next;
    return entry ? entry->beSym : 0;
}

int Contains(_tag_NSYMLIST *, tagSYMBOL *);
void BGIAllocateUnsafeLocal(tagSYMBOL *);
void RtcAllocateAddrTaken(tagSYMBOL *);
long allotemp(long, long);

static __forceinline bool needsAddress(tagSYMBOL *sym)
{
    if (sym->field_4 &&
        (!(tlsContext.func->frameFlags & 1) || sym->kind != 1 || !(sym->flags42 & 0x80))) {
        if (SSGetBESym(sym)) {
            if (SSGetBESym(sym)->equiv->symbol &&
                ((SSGetBESym(sym)->flags & 2) || (SSGetBESym(sym)->type & 0x1f000) == 0x6000 ||
                 (SSGetBESym(sym)->type & 0x1f000) == 0x7000))
                return true;
        } else if ((sym->flags & 0x2000) || (sym->baseType & 0x1f) == 6) {
            return true;
        }
    }
    return false;
}

class StackPack {
    void StkAllocateAutomatic(tagSYMBOL *);
    void StkAllocateTemp(tagSYM *);
    void StkAllocateInstrLocals(Tuple *, int);
    void StkAllocateLocals(tagFUNC *, int);
};

// @ 0x1005f9d0 forced 0,3,4,5,8,9,10,11,12,13,16,18,19,21,22,24,28,29,30,31,17,25,26,20,23,27/1,2,6,7,14,15; shrinkwrap off
void StackPack::StkAllocateAutomatic(tagSYMBOL *sym)
{
    if ((tlsContext.module->flags & 0x78000000) && Contains(&(*(_tag_NSYMLIST *)tlsContext.unsafeLocals), sym)) {
        BGIAllocateUnsafeLocal(sym);
    } else if (tlsContext.rtcStackVerify && (needsAddress(sym) || sym == ((tagSYMBOL *&)tlsContext.tls_e0e8[1]))) {
        RtcAllocateAddrTaken(sym);
    } else {
        long size = SSGetBESym(sym) ? SSGetBESym(sym)->equiv->size : sym->size;
        sym->flags |= 0x800;
        long align = 1L << (sym->alignment >> 4);
        long limit = tlsContext.func->stackAlignment;
        sym->offset = allotemp(size, align < (limit ? limit : 16) ? align : (limit ? limit : 16));
    }
    if (SSGetBESym(sym))
        SSGetBESym(sym)->flags |= 0x20;
}

struct ExtraLocals {
    char field_0[0x14];
    tagSYMBOL *symbol;
};
struct ProfileOperands {
    char field_0[0x20];
    Tuple *first, *second, *third, *fourth;
};

static __forceinline bool isProfileBranch(Tuple *t)
{
    unsigned op = t->opcode;
    return t->field_3c || op == 0x54d || (op > 0x5bb && op < 0x71d &&
        op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af);
}
