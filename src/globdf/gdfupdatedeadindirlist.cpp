// Takes the indirect variables that may have been used off the list of dead ones.
#include "context.h"
struct tagSYMBOL { char field_0[0x28]; unsigned pas; };
struct tagSYM;
struct INDIRADDRESS { char field_0[0xc]; tagSYM *base; };
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;              // 0x04
    int field_8;
    tagSYM *first;                  // 0x0c
    tagSYM *next;                   // 0x10
    int field_14[2];
    INDIRADDRESS *address;          // 0x1c
    int field_20[3];
    tagSYM *nextDead;               // 0x2c
    char field_30[9];
    unsigned char isDead;           // 0x39
};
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
            if (ItfPasInterf(pas, indir->address->base->symbol->pas))
                indir->isDead = 0;
            else {
                indir->nextDead = kept;
                kept = indir;
            }
        }
        tlsContext.deadIndirs = kept;
    }
}
