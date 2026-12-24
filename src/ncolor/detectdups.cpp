// Reset candidate state before checking duplicate spills for legal renames.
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
struct SymbolTable {
    char pad_0[0x10];
    SymbolBlock *blocks;
};
// Match dds_pairs.cpp and ddsconsider.cpp. The list ends at a sentinel.
struct tagNCOLDDSSYM {
    Symbol *first, *second, *third;
    tagNCOLDDSSYM *next;
};
struct State {
    char pad_0[0xdcf4];
    int optimizing;
    char pad_dcf8[0xf6bc - 0xdcf8];
    tagNCOLDDSSYM end;
    tagNCOLDDSSYM *groups;
    char pad_f6d0[0x11534 - 0xf6d0];
    SymbolTable *symbols;
};
extern __declspec(thread) State tls_0;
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
    if (!tls_0.optimizing || FWvmSafe.value)
        return;
    for (SymbolBlock *b = tls_0.symbols->blocks; b; b = b->next) {
        for (Symbol *s = b->entries; s < b->end; ++s) {
            if (s->kind == 0x10)
                continue;
            s->group = 0;
            s->bits = 0;
            s->eligible = 1;
            s->primary = 0;
        }
    }
    tls_0.end.first = 0;
    tls_0.end.next = 0;
    tls_0.groups = &tls_0.end;
    NColDdsDetermineCandidatePairs(func);
    if (tls_0.groups != &tls_0.end) {
        NColDdsCalcGenKill(func);
        NColDdsPropagateLiveness(func);
        NColDdsVerifyLegalRenames(func);
        if (NColDdsRemaining())
            NColDdsRenameCandidates(func);
    }
}
