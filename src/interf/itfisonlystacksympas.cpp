// Whether a points-to set names nothing but stack symbols of this function.
#include "context.h"
class Tuple;
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    Tuple *last;
};
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    unsigned char pool;
};
struct tagPAS {
    tagPAS *next;
    tagSYM *sym;
};
#include "accessors.h"
CHECKED_READ(kind)
CHECKED_READ(tls_ec48)
struct tagINDIR {
    unsigned set;
    int field_4[3];
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
// @ 0x1019abf0 forced 0,1,2,3,4,5,6,7,8,9,16,17,12,14,15,13,10,11
int ItfIsOnlyStackSymPas(unsigned set)
{
    int optimize = tlsContext.optimizing;
    if (set == 1 || !optimize || FWvmSafe.value || !tlsContext.hasPas)
        return 0;
    if (set >= Read_tls_ec48(&tlsContext))
        set = ((tagINDIR *&)tlsContext.pasMap)[set - Read_tls_ec48(&tlsContext)].set;
    tagPAS *pas = tlsContext.pasLists[set];
    if (!pas || SbvTestBit(tlsContext.tls_ecfc, set))
        return 0;
    for (; pas; pas = pas->next) {
        tagSYM *sym = pas->sym;
        if (Read_kind(sym) == 0xc) {
            if (sym == tlsContext.tls_ec30 || sym == tlsContext.tls_ec34)
                return 0;
        } else if (Read_kind(sym) != 5 && Read_kind(sym) != 4)
            return 0;
    }
    return 1;
}

