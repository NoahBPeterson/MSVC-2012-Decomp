// Whether a points-to set names nothing but stack symbols of this function.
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
CHECKED_READ(firstIndir)
struct tagINDIR {
    unsigned set;
    int field_4[3];
};
struct ITFSTATE {
    char field_0[0xdcf4];
    int field_dcf4;
    char field_dcf8[0xebc0 - 0xdcf8];
    int field_ebc0;
    char field_ebc4[0xebf0 - 0xebc4];
    tagPAS **sets;          // 0xebf0
    char field_ebf4[0xec1c - 0xebf4];
    tagINDIR *indirs;       // 0xec1c
    char field_ec20[0xec30 - 0xec20];
    tagSYM *field_ec30;
    tagSYM *field_ec34;
    char field_ec38[0xec48 - 0xec38];
    unsigned firstIndir;    // 0xec48
    char field_ec4c[0xecfc - 0xec4c];
    tagBV *field_ecfc;
};
extern __declspec(thread) ITFSTATE tls_0;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
// @ 0x1019abf0 forced 0,1,2,3,4,5,6,7,8,9,16,17,12,14,15,13,10,11
int ItfIsOnlyStackSymPas(unsigned set)
{
    int optimize = tls_0.field_dcf4;
    if (set == 1 || !optimize || FWvmSafe.value || !tls_0.field_ebc0)
        return 0;
    if (set >= Read_firstIndir(&tls_0))
        set = tls_0.indirs[set - Read_firstIndir(&tls_0)].set;
    tagPAS *pas = tls_0.sets[set];
    if (!pas || SbvTestBit(tls_0.field_ecfc, set))
        return 0;
    for (; pas; pas = pas->next) {
        tagSYM *sym = pas->sym;
        if (Read_kind(sym) == 0xc) {
            if (sym == tls_0.field_ec30 || sym == tls_0.field_ec34)
                return 0;
        } else if (Read_kind(sym) != 5 && Read_kind(sym) != 4)
            return 0;
    }
    return 1;
}

