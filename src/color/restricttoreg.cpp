// RestrictToReg: keep only one preferred register for a symbol.
// Self-contained copy of the old allocator's structures (src/color/color.h).

#include "symbol.h"

struct tagBV;
struct tagPref;

struct tagPref {
    tagPref *next;                                      // 0x00
    tagSYM *sym;                                        // 0x04
    int count;                                          // 0x08
};

int __fastcall CmdLoadCost(tagSYM *sym);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall SbvFreeList(tagBV *bv);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);

// @ 0x101baec0 exact
int __fastcall RestrictToReg(tagSYM *sym)
{
    if (CmdLoadCost(sym->def_4) + sym->benefit_44 > 0) {
        tagSYM *best = 0;
        tagPref *p = (tagPref *)sym->prefs;
        if (!p)
            return 0;
        int bv = sym->id_24;
        int bestCount = 0;
        do {
            tagSYM *ps = p->sym;
            unsigned long reg = ps->regnum;
            if (SbvTestBit((tagBV *)bv, reg)) {
                if (!best || p->count > bestCount) {
                    best = p->sym;
                    bestCount = p->count;
                }
            }
            p = p->next;
        } while (p);
        if (best) {
            SbvFreeList((tagBV *)sym->id_24);
            SbvSetBit((tagBV *)sym->id_24, best->regnum);
            sym->benefit_44 = 1;
            return 1;
        }
    }
    return 0;
}
