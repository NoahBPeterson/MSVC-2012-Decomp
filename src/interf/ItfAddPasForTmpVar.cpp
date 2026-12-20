// interf.obj: give a temporary variable a PAS number of its own (or find the one it already belongs to).
#include "internal.h"

struct tagPAS {
    tagPAS *next;
    tagSYM *sym;
};
struct tagSYMBOL;

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) tagPAS **tls_ebf0;             // list of symbols per pas
extern __declspec(thread) tagBV **tls_ebf4;              // bit vector per pas
extern __declspec(thread) unsigned tls_ec48;             // the next free pas number
extern __declspec(thread) unsigned tls_ec50;             // size of a new bit vector
extern __declspec(thread) unsigned tls_eca4;             // first pas number of the temporaries
extern __declspec(thread) unsigned tls_eca8;             // first bit of the temporaries
extern __declspec(thread) unsigned tls_ecac;             // next temporary pas number
extern __declspec(thread) unsigned tls_ecb0;             // next temporary bit
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

int __fastcall ItfIsMemberOfPas(tagSYM *sym, unsigned pas);
tagPAS *__fastcall AddToPas(tagPAS *list, tagSYM *sym, int pool);
tagBV *__fastcall FbvCreate(tagMEMPOOL pool, unsigned long bits);
void __fastcall FbvSetBit(tagBV *bv, unsigned long bit);
void __fastcall SSSetPASIndex(tagSYMBOL *sym, unsigned pas);

// @ 0x10103220 open 73% frame: original loads tls_eca4 twice with no stack store (its third frame slot is dead); here the local `first` is spilled to [ebp-0xc] and the cold reset block is not moved out of line
void __fastcall ItfAddPasForTmpVar(tagSYM *tmp)
{
    tagSYM *sym = tmp->field_c;
    tagSYMBOL *symbol = (tagSYMBOL *)sym->field_4;
    if (tls_dcf4 && !FWvmSafe) {
        unsigned first = tls_eca4;
        unsigned end = tls_ec48;
        for (unsigned i = first; i < end; i++) {
            if (ItfIsMemberOfPas(sym, i)) {
                SSSetPASIndex(symbol, i);
                return;
            }
        }
        if (tls_ecac >= end) {
            tls_ecac = first;
            tls_ecb0 = tls_eca8;
        }
        unsigned pas = tls_ecac++;
        unsigned bit = tls_ecb0++;
        tls_ebf0[pas] = AddToPas(tls_ebf0[pas], sym, 0);
        if (!tls_ebf4[pas])
            tls_ebf4[pas] = FbvCreate((tagMEMPOOL)1, tls_ec50);
        FbvSetBit(tls_ebf4[pas], bit);
        SSSetPASIndex(symbol, pas);
    } else {
        SSSetPASIndex(symbol, 1);
    }
}
