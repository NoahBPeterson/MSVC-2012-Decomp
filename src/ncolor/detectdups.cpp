// Reset candidate state before checking duplicate spills for legal renames.
#include "context.h"
struct tagFUNC;
struct tagNCOLDDSSYM;
struct Symbol {
    char pad_0[8];
    unsigned char kind;
    char pad_9[0x2f];
    tagNCOLDDSSYM *group;
    unsigned bits;
    int eligible, primary;
    char pad_48[0x1c];
};
struct SymbolBlock {
    SymbolBlock *next;
    Symbol *end;
    int field_8;
    Symbol entries[1];
};
struct tagBESYMTAB {
    char pad_0[0x10];
    SymbolBlock *blocks;
};
// Match dds_pairs.cpp and ddsconsider.cpp. The list ends at a sentinel.
struct tagNCOLDDSSYM {
    Symbol *first, *second, *third;
    tagNCOLDDSSYM *next;
};
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

void NColDdsDetermineCandidatePairs(tagFUNC *);
void NColDdsCalcGenKill(tagFUNC *);
void NColDdsPropagateLiveness(tagFUNC *);
void NColDdsVerifyLegalRenames(tagFUNC *);
int NColDdsRemaining();
void NColDdsRenameCandidates(tagFUNC *);

// @ 0x1017a7c0 forced 0,13,1,2,8,9,10,11,12,3,7,4,6,5; shrinkwrap off
void NColDetectDuplicateSpills(tagFUNC *func)
{
    if (!tlsContext.optimizing || FWvmSafe.value)
        return;
    for (SymbolBlock *b = tlsContext.symtab->blocks; b; b = b->next) {
        for (Symbol *s = b->entries; s < b->end; ++s) {
            if (s->kind == 0x10)
                continue;
            s->group = 0;
            s->bits = 0;
            s->eligible = 1;
            s->primary = 0;
        }
    }
    (*(tagNCOLDDSSYM *)tlsContext.tls_f6bc).first = 0;
    (*(tagNCOLDDSSYM *)tlsContext.tls_f6bc).next = 0;
    tlsContext.groups = &(*(tagNCOLDDSSYM *)tlsContext.tls_f6bc);
    NColDdsDetermineCandidatePairs(func);
    if (tlsContext.groups != &(*(tagNCOLDDSSYM *)tlsContext.tls_f6bc)) {
        NColDdsCalcGenKill(func);
        NColDdsPropagateLiveness(func);
        NColDdsVerifyLegalRenames(func);
        if (NColDdsRemaining())
            NColDdsRenameCandidates(func);
    }
}
