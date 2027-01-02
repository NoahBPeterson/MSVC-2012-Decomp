#include "fesymbol.h"
#include "symbol.h"
#include "flowblocks.h"
#include "bottomup.h"
#include "context.h"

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

