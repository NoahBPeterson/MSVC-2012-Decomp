// Removing a symbol from a PAS index.
#include "internal.h"

extern __declspec(thread) int tls_index;

// Thread-local state of the PAS index (offsets in the thread's block).
extern __declspec(thread) unsigned tls_ec48;            // the pas number the map table starts at
struct PasMapEntry {                                    // one 16-byte entry of the map table
    unsigned field_0;                                   // the pas number the entry gives
    unsigned field_4;
    unsigned field_8;
    unsigned field_c;
};
extern __declspec(thread) PasMapEntry *tls_ec1c;        // the map table
extern __declspec(thread) tagBV **tls_ebf4;             // a bit vector per pas
struct PasIndexEntry {                                  // the list of indexed symbols, one entry per symbol
    PasIndexEntry *next;
    tagSYM *sym;
};
extern __declspec(thread) PasIndexEntry **tls_ebf0;     // a list per pas

int ItfIsAggregatePasIndex(unsigned pas);
unsigned ItfGetSymNum(tagSYM *sym);
void FbvClrBit(tagBV *bv, unsigned long bit);

// Take `sym` out of the list of its pas and clear its bit in that pas's bit vector.
// @ 0x101ccca0 exact
void ItfRemoveSymFromPasIndex(unsigned pas, tagSYM *sym)
{
    PasIndexEntry *prev = 0;
    // The original reads the limit twice: into the compare and into the subtraction. Two plain reads would be
    // merged into one by the compiler; the volatile read is the one it folds into the compare.
    if (pas >= *(volatile unsigned *)&tls_ec48)
        pas = tls_ec1c[pas - tls_ec48].field_0;
    if (!ItfIsAggregatePasIndex(pas)) {
        tagBV *bv = tls_ebf4[pas];
        if (bv) {
            PasIndexEntry *entry = tls_ebf0[pas];
            if (entry) {
                do {
                    if (entry->sym == sym) {
                        FbvClrBit(bv, ItfGetSymNum(sym));
                        // `!prev` tested first: the other way round the compiler inverts the branch.
                        if (!prev)
                            tls_ebf0[pas] = entry->next;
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
