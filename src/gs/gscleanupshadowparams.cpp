#include "sympool.h"
#include "besymtab.h"
#include "fesymbol.h"
#include "symbol.h"
#include "flowblocks.h"
#include "bottomup.h"
#include "context.h"

void SbvFree(tagBV *);

// @ 0x10051a70 forced 0,1,2,7,3,6,4,5,8,9,10
void GSCleanupShadowParams()
{
    SbvFree(tlsContext.shadowParams);
    tlsContext.shadowParams = 0;
    for (tagSYMPOOL *chunk = tlsContext.symtab->pools; chunk; chunk = chunk->next) {
        for (tagSYM *sym = chunk->symbols; sym < chunk->free; ++sym) {
            if (sym->kind != 0x10 && sym->shadowParams) {
                SbvFree(sym->shadowParams);
                sym->shadowParams = 0;
            }
        }
    }
}

