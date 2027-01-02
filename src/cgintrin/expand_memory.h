// What the expansions of va_start, the locked operations and the string instructions use: tuples, types, symbols and
// the functions that make them.
#pragma once
#include "symbol.h"
#include "accessors.h"
#include "context.h"
struct tagSYM;
class Tuple;
enum tagMEMPOOL { MEMPOOL_0 = 0 };
enum TyBaseType { TYBT_UNKNOWN = 0, TYBT_2 = 2 };
enum TyFEAlign { TYFEA_DEFAULT = 0 };


#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x47];
    unsigned short flags_47;
};
#pragma pack(pop)

typedef void (*Insertion)(Tuple *, Tuple *);


class ValidateNoWorkerWrite;
template <class T, class Validator> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern AccessControlled<int, ValidateNoWorkerWrite> NoPrefetch;
extern const unsigned long SymExtractOpcode[];
// The types of constants, operands and the flags (g_103fa608).
extern TupleType g_103fa5bc, g_103fa5dc, g_103fa5e8, g_103fa608;

struct tagMOD {
    char field_0[0x398];
    union {                                         // what the target is
        unsigned flags_398;
        unsigned char byte_398;
    };
};

unsigned MscGetSrcPasIndex(Tuple *);
Tuple *CgiSetupXVal(TupleType, Tuple *value, Tuple *where);
Tuple *LoMakeTmpVarReg(TupleType);
Tuple *SzoRetypeLeaf(Tuple *, TupleType, int);
tagSYMBOL *newlabel();
tagSYM *RegGetSubReg(tagSYM *, int bits, int offset);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long size, long offset);
tagSYM *SymMakeTmpVar(TupleType);

// The size of a type, read through an accessor like the fields.
static __forceinline unsigned SizeOf(const TupleType &type)
{
    __assume(&type != 0);
    return type.bits & 0xfff;
}

CHECKED_READ(kind)
CHECKED_READ(sym)

// Reads the kind into a register before the compare.
static __forceinline int IsKind(Tuple *t, int wanted)
{
    unsigned char kind = t->kind;
    return kind == wanted;
}
