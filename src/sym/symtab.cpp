// Symbol tables: the one installed for the current thread.
#include "sympool.h"
#include "besymtab.h"
#include "symbol.h"
#include <cstring>
#include "context.h"

struct tagSYMBOL;

// A symbol, 0x64 bytes.

// A run of symbols in one allocation.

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
    for (tagSYMPOOL *chunk = tab->pools; chunk; chunk = chunk->next) {
        for (tagSYM *s = chunk->symbols; s < chunk->free; ++s) {
            if (s->kind == 0x10)
                continue;
            if (s->symbol)
                SSSetBESym(s->symbol, s->be_sym);
        }
    }
}
