#pragma once
#include "symbol.h"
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
