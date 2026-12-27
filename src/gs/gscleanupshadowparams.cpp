#include "flowblocks.h"
#include "bottomup.h"
#include "context.h"

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)

struct SymInfo {
    char field_0[0x50];
    BottomUpInformation info;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    int field_24;
    unsigned number;
    char field_2c[8];
    unsigned char kind;
    char field_35[6];
    unsigned flags_3b;
    unsigned char storage;
    char field_40[0x18];
    SymInfo *summary;
};
#pragma pack(pop)
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    tagSYM *equiv;
    char field_10[0x10];
    unsigned long number;
    char field_24[0x20];
    tagBV *shadowParams;
    char field_48[0x1c];
};
struct SymbolChunk {
    SymbolChunk *next;
    tagSYM *end;
    int field_8;
    tagSYM symbols[1];
};
struct tagBESYMTAB {
    char field_0[0x10];
    SymbolChunk *chunks;
};
struct SymEntry {
    SymEntry *next;
    tagSYMBOL *symbol;
    tagSYM *backend;
};
void SbvFree(tagBV *);

// @ 0x10051a70 forced 0,1,2,7,3,6,4,5,8,9,10
void GSCleanupShadowParams()
{
    SbvFree(tlsContext.shadowParams);
    tlsContext.shadowParams = 0;
    for (SymbolChunk *chunk = tlsContext.symtab->chunks; chunk; chunk = chunk->next) {
        for (tagSYM *sym = chunk->symbols; sym < chunk->end; ++sym) {
            if (sym->kind != 0x10 && sym->shadowParams) {
                SbvFree(sym->shadowParams);
                sym->shadowParams = 0;
            }
        }
    }
}

