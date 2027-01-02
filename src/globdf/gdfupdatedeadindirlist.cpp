// Takes the indirect variables that may have been used off the list of dead ones.
#include "fesymbol.h"
#include "context.h"
#include "symbol.h"
struct INDIRADDRESS { char field_0[0xc]; tagSYM *base; };
void GdfMarkNonDeadIndirs(tagSYM *sym);
int ItfPasInterf(unsigned a, unsigned b);
// Drops from the dead indirection list every entry the symbol or the alias set keeps alive.
// @ 0x1018f780 forced 0,1,2,3,5,8,6,7,9,22,4/10,11,12,13,14,15,16,17,18,19,20,21
void GdfUpdateDeadIndirList(tagSYM *sym, unsigned pas)
{
    if (sym) {
        if (sym->first == sym) {
            for (tagSYM *part = sym; part; part = part->next)
                GdfMarkNonDeadIndirs(part);
        } else
            GdfMarkNonDeadIndirs(sym);
        tagSYM *kept = 0;
        while (tagSYM *indir = tlsContext.deadIndirs) {
            tlsContext.deadIndirs = tlsContext.deadIndirs->nextDead;
            if (indir->isDead) {
                indir->nextDead = kept;
                kept = indir;
            }
        }
        tlsContext.deadIndirs = kept;
    } else if (!pas) {
        while (tagSYM *indir = tlsContext.deadIndirs) {
            tlsContext.deadIndirs = tlsContext.deadIndirs->nextDead;
            indir->isDead = 0;
        }
    } else {
        tagSYM *kept = 0;
        while (tagSYM *indir = tlsContext.deadIndirs) {
            tlsContext.deadIndirs = tlsContext.deadIndirs->nextDead;
            if (ItfPasInterf(pas, ((INDIRADDRESS *)indir->field_1c_p)->base->symbol->pas))
                indir->isDead = 0;
            else {
                indir->nextDead = kept;
                kept = indir;
            }
        }
        tlsContext.deadIndirs = kept;
    }
}
