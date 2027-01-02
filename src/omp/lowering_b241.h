// What the OpenMP lowering functions (omp.obj) share: the tuples, symbols and helpers they work with.
#include "fesymbol.h"
#include "func.h"
#include "block.h"
#include "symbol.h"
#include "context.h"
#include "access.h"

class Tuple;
struct tagCORSIG;
struct tagCORSIGBUILDER;

#pragma pack(push, 1)
struct FuncInfo {
    char field_0[0xb2];
    int field_b2;
};
#pragma pack(pop)


typedef void(__fastcall *InsertFn)(Tuple *, Tuple *);


struct tagBLKNEST {
    char field_0[0xc];
    tagBLKNEST *parent;         // +0xc
    Tuple *first, *last;        // +0x10, +0x14
};
struct BlockList {
    tagBLOCK *first, *last;
};

enum tagMEMPOOL { PoolZero, PoolOutline = 8 };
enum OMPHELPER_ENUM {
    HelperFlush = 1, HelperCopyPrivate, HelperCopyPrivateCopy, HelperFork = 6, HelperDynamicInit, HelperDynamicInit64,
    HelperDynamicNext, HelperDynamicNext64, HelperStaticEnd, HelperStaticChunkOne, HelperStaticNoChunk = 14,
    HelperOrderedEnd = 0x15,
    HelperSectionsInit = 0x20, HelperSectionsNext, HelperSerialize, HelperCopyInTest, HelperSingleBegin, HelperSingleEnd
};
enum {
    KindIntrinsic = 0x12, KindPragma = 0x16,
    OpAssign = 0x510, OpUse = 0x50d, OpAdd = 0x52c, OpSub, OpCompare = 0x53d, OpCall = 0x545, OpBranchIf, OpJump
};

tagSYMBOL *newname(unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long);
tagSYMBOL *newlabel();
char *getmem(unsigned pool, unsigned size);
void freemem(tagMEMPOOL pool);
int iltype(TupleType type);
unsigned long MapOpcode(unsigned long opcode);
tagSYM *SymMakeUserVar(tagSYMBOL *);
Tuple *RdrAddCvts(Tuple **value, TupleType type, Tuple **where);
void SduMoveTreeBefore(Tuple *where, Tuple *t);
Tuple *SduRemoveNoEffect(Tuple *t, int);
Tuple *SduRemoveNoEffectDef(Tuple *leaf);

tagBLKNEST *OtlGetBlkNestNode(Tuple *t);
Tuple *OmpFindNextInstr(Tuple *t);
tagSYMBOL *OmpLibHelper(OMPHELPER_ENUM, unsigned long);
Tuple *OmpMakeHelperCall(OMPHELPER_ENUM, InsertFn, Tuple *);
tagSYMBOL *OmpGetCallSymbolInfo(OMPHELPER_ENUM);
void OmpGetLibHelperMetadata(tagSYMBOL *, OMPHELPER_ENUM, unsigned long, tagCORSIG *);
void OmpAddSymAddrArg(Tuple *, tagSYM *);
void OmpAddSymArg(Tuple *, tagSYM *);
void OmpAddIntConstArg(Tuple *, TupleType, __int64);
Tuple *OmpMakeInnerLoopAssume(unsigned char, tagSYM *, tagSYM *);
Tuple *OmpDoParallel(tagFUNC *, Tuple *);
Tuple *OmpDoCopyIn(Tuple *, Tuple *);
Tuple *OmpDoFlush(Tuple *);

tagCORSIGBUILDER *IMetaGetNewCorsigBuilder(unsigned long, int);
tagCORSIG *IMetaGetCorsigFromCorsigBuilder(tagCORSIGBUILDER *, int);
void IMetaEncodeCorsig(tagCORSIGBUILDER *, tagCORSIG *);
tagCORSIG *WvmGetCorsigFromLeafTuple(Tuple *);
unsigned long WvmGetCorsigFromTupleList(tagCORSIGBUILDER *, Tuple *, unsigned char);

extern TupleType g_103e81dc;                    // int
extern TupleType g_103e81e0;                    // no value
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;                          // FWvmSafe

// The intrinsic a tuple calls; the assertion keeps the read apart from the comparison it is for.
static __forceinline unsigned short IntrinsicOf(Tuple *t)
{
    unsigned short number = t->intrinNum;
    __assume(t != 0);
    return number;
}

static __forceinline void SetLocals(Tuple *t, tagSYM *locals)
{
    t->locals = locals;
}

static __forceinline Tuple *NewLabel()
{
    return Tuple::MakeLabel(newlabel());
}
