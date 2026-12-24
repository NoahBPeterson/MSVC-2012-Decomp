// What the OpenMP lowering functions (omp.obj) share: the tuples, symbols and helpers they work with.
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple;
struct tagCORSIG;
struct tagCORSIGBUILDER;

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    char field_24[0x31];
    tagCORSIG *signature;       // +0x55
    char field_59[0x27];
    struct FuncInfo *info;      // +0x80
};
struct FuncInfo {
    char field_0[0xb2];
    int field_b2;
};
#pragma pack(pop)

struct tagSYM {
    union {
        tagSYM *next;           // in a list of a block's locals
        unsigned typeBits;
    };
    char field_4[0x14];
    Tuple *def;                 // +0x18, the tuple that computes it

    TupleType &type() { return *(TupleType *)this; }
};

typedef void(__fastcall *InsertFn)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;                // +0x18
    union {
        void *block;
        unsigned char leafFlags;
    };
    unsigned short line;        // +0x20
    unsigned short field_22;
    tagSYM *sym;                // +0x24
    union {
        tagSYM *locals;         // +0x28, of a block's first and last tuple
        int field_28;
        __int64 value;
    };
    Tuple *src;                 // +0x30
    Tuple *dst;
    int field_38;
    tagSYMBOL *helper;          // +0x3c
    int field_40;
    int field_44;
    unsigned short intrinNum;   // +0x48

    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertListAfter(Tuple *where, Tuple *t);
    static void MoveAfter(Tuple *where, Tuple *t);
    static void MoveBefore(Tuple *where, Tuple *t);
    static void Remove(Tuple *t, int flags);
    static void Replace(Tuple *t, Tuple *with);
    static void RemoveSrc(Tuple *t, Tuple *leaf);
    static Tuple *UnlinkSrc(Tuple *t, Tuple *leaf);
    static Tuple *AppendSrc(Tuple *t, Tuple *leaf);
    static Tuple *InsertSrc2(Tuple *t, Tuple *leaf);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *leaf, Tuple *with);
    static Tuple *ReplaceDst(Tuple *t, Tuple *leaf, Tuple *with);
    static Tuple *FindUse(Tuple *t, Tuple **use);
    static Tuple *UseLeaf(Tuple *t);
    static Tuple *MakeUserAddr(tagSYMBOL *sym);
    static Tuple *MakeUserVar(tagSYMBOL *sym);
    static Tuple *MakeTmpVar(TupleType type);
    static Tuple *MakeTmpReg(TupleType type);
    static Tuple *MakeSymSimple(tagSYM *sym);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakePragma(unsigned long opcode);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src, InsertFn insert, Tuple *where);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src, InsertFn insert, Tuple *where);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b, InsertFn insert, Tuple *where);
    static Tuple *MakeTmpCompare(unsigned long opcode, TupleType type, Tuple *a, Tuple *b, InsertFn insert, Tuple *where);
    static Tuple *MakeTmpCall(unsigned long opcode, TupleType type, Tuple *callee, unsigned char, InsertFn insert,
                              Tuple *where);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char condition, Tuple *target, Tuple *a, Tuple *b,
                             InsertFn insert, Tuple *where);
    static Tuple *MakeIntrinsic(unsigned long opcode, TupleType type, Tuple *dst, Tuple *, Tuple *, Tuple *, Tuple *,
                                unsigned short number, InsertFn insert, Tuple *where);
    static Tuple *ChangeToCall(Tuple *t, unsigned long opcode, Tuple *callee, unsigned char);
};

struct tagBLKNEST {
    char field_0[0xc];
    tagBLKNEST *parent;         // +0xc
    Tuple *first, *last;        // +0x10, +0x14
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first, *last;        // +0x1c, +0x20
};
struct BlockList {
    tagBLOCK *first, *last;
};
struct tagFUNC {
    tagSYMBOL *sym;
    int field_4;
    BlockList *blocks;          // +8
    char field_c[0x3c];
    int firstLine;              // +0x48
    char field_4c[0x9c];
    unsigned : 23;              // +0xe8
    unsigned hasOmp : 1;        // it still holds constructs to lower
    unsigned hasParallel : 1;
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
extern int g_103f99a4;                          // FWvmSafe
extern __declspec(thread) tagSYM *tls_108c0;    // the user variables made last
extern __declspec(thread) int tls_123f4;        // managed code: the helpers need metadata
extern __declspec(thread) int tls_dcf4;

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
