// build: /O2
// Clear the scratch fields of every symbol in the allocator's symbol table.
#include "context.h"
struct Symbol {
    char pad[8];
    unsigned char kind;                             // 0x8
    char pad_9[0x2f];
    unsigned field_38;                              // 0x38
    unsigned field_3c;                              // 0x3c
    unsigned field_40;                              // 0x40
    unsigned field_44;                              // 0x44
    char pad_48[0x64 - 0x48];
};

struct SymBlock {
    SymBlock *next;                                 // 0x0
    char *end;                                      // 0x4: one past the last symbol
    char pad_8[0x4];
    Symbol symbols[1];                              // 0xc
};

struct tagBESYMTAB {
    char pad[0x10];
    SymBlock *blocks;                               // 0x10
};

extern "C" {
}

// @ 0x10179100 exact
void NColZeroSymScratch(void)
{
    for (SymBlock *b = tlsContext.symtab->blocks; b; b = b->next) {
        for (Symbol *s = b->symbols; (char *)s < b->end; s = (Symbol *)((char *)s + sizeof(Symbol))) {
            if (s->kind == 0x10)
                continue;
            s->field_38 = 0;
            s->field_3c = 0;
            s->field_40 = 0;
            s->field_44 = 0;
        }
    }
}
