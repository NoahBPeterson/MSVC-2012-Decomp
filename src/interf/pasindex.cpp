// Removing a symbol from a PAS index.
#include "internal.h"
#include "context.h"

struct PasMapEntry {                                    // one 16-byte entry of the map table
    unsigned field_0;                                   // the pas number the entry gives
    unsigned field_4;
    unsigned field_8;
    unsigned field_c;
};
struct tagPAS {                                  // the list of indexed symbols, one entry per symbol
    tagPAS *next;
    tagSYM *sym;
};

int ItfIsAggregatePasIndex(unsigned pas);
unsigned ItfGetSymNum(tagSYM *sym);
void FbvClrBit(tagBV *bv, unsigned long bit);

// Take `sym` out of the list of its pas and clear its bit in that pas's bit vector.
// @ 0x101ccca0 exact
void ItfRemoveSymFromPasIndex(unsigned pas, tagSYM *sym)
{
    tagPAS *prev = 0;
    // The original reads the limit twice: into the compare and into the subtraction. Two plain reads would be
    // merged into one by the compiler; the volatile read is the one it folds into the compare.
    if (pas >= *(volatile unsigned *)&tlsContext.tls_ec48)
        pas = ((PasMapEntry *&)tlsContext.pasMap)[pas - tlsContext.tls_ec48].field_0;
    if (!ItfIsAggregatePasIndex(pas)) {
        tagBV *bv = tlsContext.pasSets[pas];
        if (bv) {
            tagPAS *entry = tlsContext.pasLists[pas];
            if (entry) {
                do {
                    if (entry->sym == sym) {
                        FbvClrBit(bv, ItfGetSymNum(sym));
                        // `!prev` tested first: the other way round the compiler inverts the branch.
                        if (!prev)
                            tlsContext.pasLists[pas] = entry->next;
                        else
                            prev->next = entry->next;
                        return;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry);
            }
        }
    }
}
