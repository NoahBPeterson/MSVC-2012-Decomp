#pragma once
#include "tuple.h"
#include "context.h"

class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass, Ltcg, FWvmSafe, PogoMasterFlag;
struct tagMOD {
    char field_0[0x398];
    unsigned char flags;
};
struct tagCALLGRAPHNODE {
    char field_0[0xfc];
    unsigned flags;
};
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    char field_24[0x34];
    tagCALLGRAPHNODE *node;
};
struct tagFUNC { tagSYMBOL *symbol; };
struct tagSYM {
    unsigned field_0;
    tagSYMBOL *symbol;
    unsigned char storage, field_9, field_a, flags;
    tagSYM *base;
    char field_10[0x10];
    unsigned reg;
    unsigned field_24;
    long offset;
    unsigned field_2c;
    unsigned char alignment;
    char field_31[0xf];
    tagSYM *original;
};

__forceinline bool skipAlignment()
{
    return tlsContext.managed && (tlsContext.module->flags & 1);
}

// Alignment is stored as one plus the base-two logarithm.
inline unsigned char encodeAlignment(unsigned bytes)
{
    unsigned log = 0;
    while (bytes >>= 1)
        ++log;
    unsigned char encoded = (unsigned char)log;
    return ++encoded;
}

unsigned char WpaTDConvertIntValToAlign(__int64);
int WpaTDLeafHasMemRefAlignInfo(Tuple *, unsigned char *);
