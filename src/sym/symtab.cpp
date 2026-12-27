// Symbol tables: the one installed for the current thread.
#include <cstring>
#include "context.h"

struct tagSYM;
struct tagSYMBOL;
struct tagSYMTAB;

// A symbol, 0x64 bytes.
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;                                  // +4
    unsigned char kind;                                 // +8
    unsigned char field_9[3];
    tagSYM *be_sym;                                     // +0xc
    char rest[0x64 - 0x10];
};

// A run of symbols in one allocation.
struct SymChunk {
    SymChunk *next;                                     // +0
    tagSYM *end;                                        // +4
    int field_8;
    tagSYM first[1];                                    // +0xc
};

struct tagBESYMTAB {
    char field_0[0x10];
    SymChunk *chunks;                                   // +0x10
};

void __fastcall SymInit();
void __fastcall SSSetBESym(tagSYMBOL *, tagSYM *);
tagBESYMTAB *__fastcall SymSwapSymtab(tagBESYMTAB *);

// Install a new symbol table and return the old one. A null argument reinstalls the initial table.
// @ 0x101e6b80 exact
tagBESYMTAB *__fastcall SymSwapSymtab(tagBESYMTAB *table)
{
    tagBESYMTAB *old = tlsContext.symtab;
    if (!table)
        SymInit();
    else
        tlsContext.symtab = table;
    return old;
}

// Reset the back-end symbol of every ordinary symbol in the current table.
// @ 0x101e6b30 exact
void __fastcall SymReset()
{
    tagBESYMTAB *tab = tlsContext.symtab;
    for (SymChunk *chunk = tab->chunks; chunk; chunk = chunk->next) {
        for (tagSYM *s = chunk->first; s < chunk->end; ++s) {
            if (s->kind == 0x10)
                continue;
            if (s->symbol)
                SSSetBESym(s->symbol, s->be_sym);
        }
    }
}
