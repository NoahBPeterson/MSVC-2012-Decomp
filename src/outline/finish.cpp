// Clearing per-symbol state at the end of the outlining pass.
#include "fleet/tuple_s062.h"
#include "context.h"

#pragma pack(push, 1)
struct FinishEntry {
    char pad_0[8];
    unsigned char kind;
    char pad_9[0x30];
    int field_39;
    unsigned char field_3d;
    char pad_3e[2];
    int field_40;
};
#pragma pack(pop)

struct FinishBlock {
    FinishBlock *next;
    char *end;
    char pad_8[4];
    FinishEntry entries[1];             // inline array, starts at 0xc
};

struct tagBESYMTAB {
    char pad_0[0x10];
    FinishBlock *blocks;
};

// @ 0x101de690 exact
void __fastcall OtlFinish()
{
    for (FinishBlock *b = tlsContext.symtab->blocks; b; b = b->next) {
        for (FinishEntry *e = b->entries; (char *)e < b->end; e = (FinishEntry *)((char *)e + 0x64)) {
            if (e->kind == 0x10)
                continue;
            e->field_39 = 0;
            e->field_3d = 0;
            e->field_40 = 0;
        }
    }
}
