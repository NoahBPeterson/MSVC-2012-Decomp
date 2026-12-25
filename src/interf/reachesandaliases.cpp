// build: /O2 /Oy /Zc:wchar_t-
// ComputeReachesAndAliases (interf.obj): walks the blocks with the set of definitions that reach each instruction. It
// records what every tracked definition may point at, gives every indirect access, call, intrinsic and inline assembly
// block its points-at sets, and marks the values that escape. Returns the next free scope number.
#include "accessors.h"

extern "C" void *__cdecl memset(void *, int, unsigned);

struct tagSYM;
struct tagSYMBOL;
struct tagPAS;
struct tagFUNC;
struct tagASMINFO;
struct tagSEHINFO;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

// A local that a scope marker names.
struct ScopeLocal {
    ScopeLocal *next;
    tagSYMBOL *symbol;
};

class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;                                // 04
    int opcode;                                 // 08
    unsigned char kind, flags;                  // 0c: flag 1 is an instruction
    unsigned char field_e, condition;
    TupleType type;                             // 10
    int field_14;
    union { Tuple *prev; unsigned definition; };    // 18: an operand that is written has its definition's number here
    unsigned operandFlags;                      // 1c
    unsigned short line, field_22;              // 20

    Tuple(unsigned char k) : kind(k) {}
    static Tuple *AppendSrc(Tuple *t, Tuple *leaf);
    static Tuple *AppendDst(Tuple *t, Tuple *leaf);
    static Tuple *PrependSrc(Tuple *t, Tuple *leaf);
    static Tuple *PrependDst(Tuple *t, Tuple *leaf);
    static Tuple *AppendSrcSymSet(Tuple *t, unsigned pas);
    static Tuple *AppendDstSymSet(Tuple *t, unsigned pas);
    static Tuple *MakeSymSet(unsigned pas);
    static Tuple *MakeExcept(unsigned long opcode, TupleType type);
    static void Free(Tuple *t);
};
struct ExceptInfo;
// The members that depend on the kind of a tuple: an operand's, and an instruction's or a marker's.
class OpTuple : public Tuple {
public:
    union { tagSYM *sym; tagSYMBOL *label; };   // 24
    union { unsigned pasIndex; ScopeLocal *locals; __int64 value; struct { int field_28; tagSYM *indirect; }; };  // 28
    OpTuple *src, *dst;                         // 30, 34
    int field_38;
    union { OpTuple *inlineList; ExceptInfo *except; tagSEHINFO *tryInfo; };   // 3c
    int field_40, field_44;
    unsigned short intrinNum;                   // 48

    OpTuple *Next() { return static_cast<OpTuple *>(next); }
    OpTuple *Prev() { return static_cast<OpTuple *>(prev); }
};
class SymTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    tagSYM *sym;                                // 24
    int field_28;
    __forceinline SymTuple() : Tuple(2) {}
};
class SymSetTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    unsigned index;                             // 24
    __forceinline SymSetTuple() : Tuple(0xb) {}
};

enum {
    KIND_REG = 1, KIND_SYM = 2, KIND_ADDRESS = 3, KIND_INDIR = 5, KIND_MEMREF = 6, KIND_CONST = 7,
    KIND_CALL = 0xe, KIND_INTRINSIC = 0x12, KIND_EXCEPT = 0x14, KIND_PRAGMA = 0x16
};
enum { OP_ASSIGN = 0x510, OP_ASM = 0x555, OP_SCOPE_BEGIN = 0x598, OP_SCOPE_END = 0x599 };

struct tagPAS {
    tagPAS *next;
    tagSYM *sym;
};
struct tagBV {
    union { void *head; tagBV *nextFree; };
    signed char pool;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[4];
    void *owner;                                // 04: the symbol whose storage a restrict pointer names
    char field_8[0x20];
    unsigned long hash;                         // 28
    char field_2c[8];
    unsigned char kind;                         // 34
    char field_35;
    unsigned char field_36_0 : 3;               // 36
    unsigned char isTag : 1;
    unsigned char field_36_4 : 4;
    union { OpTuple *label; int level; struct { int field_37; int tryLevel; }; };     // 37, 3b
    unsigned char isRestrict : 1;               // 3f
    unsigned char storage : 3;
    unsigned char field_3f_4 : 4;
};
#pragma pack(pop)
struct DefinitionSet { tagBV *definitions; int field_4, field_8; tagSYM *target; };
struct tagSYM {
    TupleType type;                             // 00
    tagSYMBOL *symbol;                          // 04
    unsigned char kind, flags, flags_a, flags_b;    // 08
    tagSYM *root, *nextEquiv;                   // 0c, 10
    int field_14;
    OpTuple *definition;                        // 18: the only one, of a temporary
    char field_1c[8];
    int size, offset;                           // 24, 28
    char field_2c[8];
    tagSYM *outerScope;                         // 34
    union { DefinitionSet *sets; tagPAS *members; };    // 38
    char field_3c[0x28];
};
enum { SYM_SCOPE = 0xc, SYM_FREE = 0x10 };

struct DEFINFO {
    tagSYM *sym;
    tagPAS *pas;                                // what the value may point at
    tagBV *defs;                                // the definitions it was made from
    int field_c[3];
};
struct SCOPESTACK {
    unsigned pas;
    tagSYM *sym;
};
struct tagASMINFO {
    tagASMINFO *next;
    tagPAS *written, *read;
    tagBV *indirs;
    unsigned writtenPas, readPas;               // 10, 14
    tagSYM *scope;                              // 18
    int flags;
};

struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *first, *last;                        // 1c, 20
    char field_24[8];
    tagBV *gen;                                 // 2c
    int field_30;
    tagBV *kill, *in, *out;                     // 34, 38, 3c
};
struct tagFUNC {
    char field_0[0x48];
    unsigned firstLine;                         // 48
    char field_4c[0x98];
    unsigned flags;                             // e4
    unsigned flags_e8;
};

struct tagSEHINFO {
    tagSEHINFO *next;
    int handler;                                // 04: 2 is a __finally
    int state;
    int level;                                  // 0c
    int field_10;
    int parent;                                 // 14
    int field_18;
    tagSYMBOL *handlerLabel;                    // 1c
    char field_20[0x10];
    tagSYMBOL *endLabel;                        // 30
};

// What the exception handling instructions keep at 3c; which part is there depends on the opcode.
struct _eh_info {
    char field_0[0x10];
    unsigned flags;                             // 10
    char field_14[0x20];
    void *scope;                                // 34
};
struct CatchLink {
    CatchLink *next;
    char field_4[0xc];
    tagSYMBOL *endLabel;                        // 10
    tagSYMBOL *object;                          // 14
};
struct TryRecord {
    char field_0[0x20];
    CatchLink *catches;                         // 20
    char field_24[4];
    OpTuple *first;                             // 28
    char field_2c[0x14];
    struct { int field_0; tagSYMBOL *label; } *body;    // 40
};
struct CatchType {
    char field_0[0xc];
    int filter;                                 // 0c
    int field_10;
    tagSYMBOL *object;                          // 14
};
struct ExceptInfo {
    CatchType *type;                            // 00
    _eh_info *info;                             // 04
    unsigned scopeKind : 3;                     // 08
    unsigned field_8_3 : 29;
    int field_c;
    TryRecord *record;                          // 10
    int parameter;                              // 14: above 0 an argument, below 0 a local
    int field_18;
    tagSYMBOL *beginLabel;                      // 1c
    char field_20[0x18];
    OpTuple *first;                             // 38
    int field_3c;
    unsigned char flags;                        // 40
    char field_41[0xb];
    tagSYMBOL *filterVar;                       // 4c
};
struct ManagedLocal { int field_0; tagSYMBOL *symbol; };

struct SymChunk {
    SymChunk *next;
    tagSYM *end;
    int field_8;
    tagSYM symbols[1];
};
struct SymTable { char field_0[0x10]; SymChunk *head; };
struct SymMapEntry {
    SymMapEntry *next;
    tagSYMBOL *symbol;
    tagSYM *sym;
    unsigned pasIndex;                          // 0c
};
struct PasMapping {
    PasMapping *next;
    unsigned from, to;
};
struct TupleLink {
    TupleLink *next;
    Tuple *tuple;
};
struct ThreadState {
    char field_0[0x5c8];
    tagBV *vectors[47];                         // 5c8: the freed bit vectors of each pool
    char field_684[0x79c - 0x684];
    Tuple *freeSymSets;                         // 79c
    char field_7a0[0xc];
    Tuple *freeSyms;                            // 7ac
    char field_7b0[0x858 - 0x7b0];
    SymMapEntry *symbols[0x400];                // 858
    char field_1858[0xdb10 - 0x1858];
    TupleLink *exits;                           // db10
    char field_db14[0x20];
    int asynchronousEh;                         // db34
    char field_db38[0xdbf4 - 0xdb38];
    tagSEHINFO *tries;                          // dbf4
    char field_dbf8[0xdcb0 - 0xdbf8];
    unsigned line;                              // dcb0: the current line in the file
    char field_dcb4[8];
    unsigned lineInFunction;                    // dcbc
    char field_dcc0[0xc];
    tagFUNC *function;                          // dccc
    char field_dcd0[0x14];
    ManagedLocal **localsEnd;                   // dce4
    int field_dce8;
    ManagedLocal **arguments;                   // dcec
    char field_dcf0[0x10];
    int withoutSummaries;                       // dd00
    char field_dd04[0x44];
    int noTry;                                  // dd48
    char field_dd4c[0xebe0 - 0xdd4c];
    int unknownEffect;                          // ebe0
    char field_ebe4[0x14];
    tagBV *symSets;                             // ebf8
    int field_ebfc;
    tagBV *activeSymSets;                       // ec00
    tagBV *modeTwo, *modeOne;                   // ec04, ec08
    char field_ec0c[0x18];
    PasMapping *volatilePas;                    // ec24
    DEFINFO *definitions;                       // ec28
    unsigned firstIndirect;                     // ec2c
    tagSYM *unknown;                            // ec30: stands for all that is not known
    tagSYM *safeGlobals;                        // ec34
    int field_ec38;
    unsigned safePas, volatileSet;              // ec3c, ec40
    tagSYM *scopeSyms;                          // ec44
    unsigned pasCount;                          // ec48
    char field_ec4c[0x1c];
    unsigned firstSymbolPas;                    // ec68
    unsigned volatileSymbolPas;                 // ec6c
    int mergeAliases;                           // ec70
    int hasBarrier;                             // ec74
    char field_ec78[0x10];
    tagBV *field_ec88;
    int field_ec8c;
    unsigned side;                              // ec90
    char field_ec94[0x5c];
    tagBV *asmSets;                             // ecf0
    tagASMINFO *asmInfo;                        // ecf4
    char field_ecf8[0xf5f0 - 0xecf8];
    Tuple *initializerCall;                     // f5f0
    char field_f5f4[0x11534 - 0xf5f4];
    SymTable *symTable;                         // 11534
    char field_11538[0x1168c - 0x11538];
    tagSYM *ehState;                            // 1168c
    char field_11690[0x123f4 - 0x11690];
    int wvm;                                    // 123f4
};
extern __declspec(thread) ThreadState tls_0;

struct tagINTR_INFO {
    unsigned __int64 flags;
    char field_8[16];
};
extern const tagINTR_INFO Intrin_attrs[];
struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern TupleType g_103f3874;                    // the type of a symbol set
extern TupleType g_103e7a9c;                    // the type of an instruction without a value

char *getmem(unsigned pool, unsigned size);
void assert(const unsigned short *, int);
void SbvSetBit(tagBV *bv, unsigned long bit);
void SbvMinus(tagBV *a, tagBV *b);
void SbvOr(tagBV *a, tagBV *b);
void SbvFree(tagBV *bv);
void SbvFreeList(tagBV *bv);
tagBV *SymReachingDefs(tagSYM *sym, tagBV *bv);
int GetUserVarsAux(tagSYM *sym, tagBV *bv, tagSYM **last, tagBV **defs, int *flagged);
void TagDefinitions(Tuple *t, tagSYM *tag, tagBV *bv);
tagPAS *AddToPas(tagPAS *list, tagSYM *sym, int pool);
void AdjustAsmInfoForCall(Tuple *t, tagASMINFO *info);
unsigned IndirPas(Tuple *t, tagBV *bv, unsigned pas, tagBLOCK *block);
unsigned IndirPasAux(tagSYM *sym, tagBV *bv, unsigned pas, tagBLOCK *block, int *out);
void ItfBuildCallInterf(Tuple *t, tagBV *bv, unsigned pas, tagSYM *scope, tagBLOCK *block);
int WpaTupIsRestrictCall(Tuple *t);
int WpaSymCanBeRestrict(tagSYM *sym);
unsigned SSGetIsWpaNoRestrict(tagSYMBOL *symbol);
void SetWorstPasForTrackingDef(Tuple *t, tagSYM *sym);
unsigned SSGetPASIndex(tagSYMBOL *symbol);
tagSYM *SSGetBESym(tagSYMBOL *symbol);
tagSYM *SymMakeUserVar(tagSYMBOL *symbol);
void ItfSimulateAssignEffect(Tuple *dst, Tuple *src, SCOPESTACK *scopes, unsigned top, tagBV *bv);
void ProcessOprGoingGlobal(Tuple *t, tagBV *bv);
int ProcessOprBeingTracked(Tuple *t, tagBV *bv, DEFINFO *def);
int ProcessOprBeingTrackedAux(Tuple *t, tagBV *bv, DEFINFO *def, int flag, int *only);
void ItfAddRestrictUserVarDerefSideEffectBarrier(Tuple *t, tagBV *bv, unsigned pas, tagBLOCK *block);
void BuildTupleListPointsAtSets(Tuple *first, Tuple *last, tagBV *bv, int writes, int reads, tagASMINFO *info, bool indirs);
void SetAsynchronousEhPas(Tuple *t, tagBV *bv, _eh_info *info, SCOPESTACK scope);
void ItfProcessFunclet(Tuple *t, tagBV *bv, SCOPESTACK *scopes, unsigned top);
int IsUsedUnaliasedGlobal(tagSYMBOL *symbol);
int ItfInstrNeedLeafPasIndexMerging(Tuple *t);
void ItfMergeLeafPasIndices(Tuple *t);
int MscInitializerOptsAreAllowed(tagFUNC *func);

__forceinline void *__cdecl operator new(unsigned, void *p) { return p; }

CHECKED_READ(definition)
CHECKED_READ(kind)
CHECKED_READ(filter)
CHECKED_READ(filterVar)
CHECKED_READ(flags)
CHECKED_READ(info)
CHECKED_READ(line)
CHECKED_READ(root)
CHECKED_READ(src)
CHECKED_READ(type)
CHECKED_READ(sym)
CHECKED_READ(activeSymSets)
CHECKED_READ(symSets)

// The kind tests give the mask itself, as the original's `and` does (docs/codegen.md, "Loops and conditions").
static __forceinline int IsSymLeaf(OpTuple *t)
{
    unsigned char kind = t->kind;
    int mask = (1 << kind) & (1 << KIND_REG | 1 << KIND_SYM);
    if (!mask)
        return 0;
    return mask;
}
// The symbol of a leaf, read again although a test just before has read it.
static __forceinline tagSYM *SymAgain(OpTuple *leaf)
{
    return *(tagSYM *volatile *)&leaf->sym;
}
static __forceinline int IsIndirLeaf(OpTuple *t)
{
    int mask = (1 << t->kind) & (1 << KIND_INDIR | 1 << KIND_MEMREF);
    if (!mask)
        return 0;
    return mask;
}

// AddToPas where the original has it in line.
static __forceinline tagPAS *AddToList(tagPAS *list, tagSYM *sym, int pool)
{
    unsigned char kind = sym->kind;
    if (kind == 10 || kind == 11)
        return list;
    for (tagPAS *p = list; p; p = p->next)
        if (p->sym == sym)
            return list;
    tagPAS *node = (tagPAS *)getmem(pool, sizeof(tagPAS));
    node->next = list;
    node->sym = sym;
    return node;
}

// SSGetPASIndex where the original has it in line.
static __forceinline SymMapEntry *FindSymbol(tagSYMBOL *symbol)
{
    SymMapEntry *entry = tls_0.symbols[symbol->hash & 0x3ff];
    if (entry) {
        do {
            if (entry->symbol == symbol)
                break;
            entry = entry->next;
        } while (entry);
    }
    return entry;
}
static __forceinline unsigned PasIndexOf(tagSYMBOL *symbol)
{
    SymMapEntry *entry = FindSymbol(symbol);
    return entry ? entry->pasIndex : 0;
}

template<unsigned Size> static __forceinline void *AllocateTuple(Tuple *&freeList)
{
    Tuple *p = freeList;
    if (p) {
        freeList = p->next;
        memset(p, 0, Size);
    } else {
        p = (Tuple *)getmem(0, Size);
    }
    __assume(p != 0);
    p->field_e |= 1;
    return p;
}

// Tuple::MakeSymSet where the original has it in line.
static __forceinline Tuple *NewSymSet(unsigned pas)
{
    SymSetTuple *t = ::new(AllocateTuple<sizeof(SymSetTuple)>(tls_0.freeSymSets)) SymSetTuple;
    t->opcode = 0x50c;
    t->type = g_103f3874;
    t->index = pas;
    if (tls_0.activeSymSets)
        SbvSetBit(Read_activeSymSets(&tls_0), pas);
    if (tls_0.symSets)
        SbvSetBit(Read_symSets(&tls_0), pas);
    return t;
}
static __forceinline Tuple *NewSym(TupleType type, tagSYM *sym)
{
    SymTuple *t = ::new(AllocateTuple<sizeof(SymTuple)>(tls_0.freeSyms)) SymTuple;
    t->opcode = 0x4fc;
    t->type = type;
    t->sym = sym;
    return t;
}

// The set of locations that the address `leaf`, a temporary, may lead to.
#define ADDRESS_PAS(name, index_of) \
    static __forceinline unsigned name(OpTuple *leaf, tagBV *bv, unsigned pas, tagBLOCK *block) \
    { \
        OpTuple *source = leaf->sym->definition->src; \
        if (source->kind == KIND_ADDRESS) \
            pas = index_of(source->sym->root->symbol); \
        else if (source->kind == KIND_SYM || source->kind == KIND_REG) \
            pas = IndirPasAux(source->sym, bv, pas, block, 0); \
        return pas; \
    }
ADDRESS_PAS(AddressPas, SSGetPASIndex)
ADDRESS_PAS(AddressPasInline, PasIndexOf)

static __forceinline tagBV *KillsOf(tagSYM *sym)
{
    tagBV *kills = sym->sets->definitions;
    __assume(sym != 0);
    return kills;
}
// The definitions that `t` makes replace the ones of the same storage.
static __forceinline void UpdateReaching(OpTuple *dst, tagBV *bv)
{
    tagSYM *sym = dst->sym;
    for (tagSYM *s = sym->root; s; s = s->nextEquiv)
        if (sym->offset <= s->offset && sym->size + sym->offset >= s->size + s->offset)
            SbvMinus(bv, KillsOf(s));
    SbvSetBit(bv, dst->definition);
}

// find_ti (except.obj)
static __forceinline tagSEHINFO *FindTry(tagSEHINFO *info, int level)
{
    if (level == tls_0.noTry)
        return 0;
    for (; info; info = info->next)
        if (info->level == level)
            return info;
    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\except.c", 2240);
    __assume(0);
}

static __forceinline void InsertBefore(Tuple *where, Tuple *t)
{
    t->prev = where->prev;
    where->prev = t;
    t->next = where;
    t->prev->next = t;
}
static __forceinline void InsertAfter(Tuple *where, Tuple *t)
{
    t->next = where->next;
    where->next = t;
    t->prev = where;
    t->next->prev = t;
}
static __forceinline void Unlink(Tuple *t)
{
    Tuple *next = t->next;
    t->prev->next = next;
    Tuple *prev = t->prev;
    t->next->prev = prev;
}
static __forceinline Tuple *FindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if (t->flags & 1)
            return t;
    return 0;
}

static __forceinline tagASMINFO *NewAsmInfo() { return (tagASMINFO *)getmem(8, sizeof(tagASMINFO)); }
static __forceinline void LinkAsmInfo(tagASMINFO *info)
{
    info->next = tls_0.asmInfo;
    tls_0.asmInfo = info;
}

static __forceinline void AppendLocalSet(Tuple *t, ManagedLocal *local)
{
    Tuple::AppendDst(t, Tuple::MakeSymSet(SSGetPASIndex(local->symbol)));
}

// False when the function's exceptions are all synchronous.
static __forceinline bool AddAsynchronousPas(tagFUNC *func, OpTuple *t, tagBV *bv, SCOPESTACK scope)
{
    if (func->flags & 0x20)
        return false;
    SetAsynchronousEhPas(t, bv, Read_info(t->except), scope);
    return true;
}

static __forceinline bool IsWholeFunctionEh(tagFUNC *func)
{
    return (func->flags_e8 & 2) || ((func->flags & 0x800000) && tls_0.wvm);
}

static __forceinline unsigned StorageOf(tagSYMBOL *symbol)
{
    unsigned storage = symbol->storage;
    __assume(symbol != 0);
    return storage;
}
static __forceinline unsigned char IsTag(tagSYMBOL *symbol)
{
    unsigned char tag = symbol->isTag;
    __assume(symbol != 0);
    return tag;
}
static __forceinline unsigned IsRestrict(tagSYMBOL *symbol)
{
    unsigned restricted = symbol->isRestrict;
    __assume(symbol != 0);
    return restricted;
}
// WpaSymIsUserRestrict
static __forceinline bool IsUserRestrict(tagSYM *sym)
{
    sym = sym->root;
    if (!sym->root->symbol || !(sym->flags_b & 0x20))
        return false;
    tagSYMBOL *symbol = sym->symbol;
    return symbol && Read_kind(symbol) == 1 && IsRestrict(symbol);
}

// @ 0x101ca080 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,102,103,104,105,106,107,108,109,110,111,113,114,115,116,117,118,119,120,121,122,123,124,125,112,126,127,128,129,130,131,132,133,134,135,136,137,138,139,140,141,142,145,146,147,148,149,150,151,152,153,154,155,156,157,158,159,160,161,162,163,164,165,168,143,144,166,167,169,170,171,172,173,174,175,176,177,178,179,180,181,182,183,184,185,186,187,188,189,192,190,191,193,194,195,196,197,198,199,200,201,202,203,204,205,206,207,208,209,210,211,212,215,213,214,216,217,218,219,220,221,222,223,224,225,226,227,228,229,230,231,232,233,234,235,236,237,238,239,240,241,242,243,244,245,246,247,248,249,250,251,252,253,254,255,256,257,258,259,260,261,262,263,264,265,266,267,268,269,270,271,272,273,274,275,276,277,278,279,280,281,282,283,284,285,286,287,288,289,290,291,292,293,294,295,296,297,298,299,300,301,302,303,304,305,306,307,308,309,310,311,312,313,314,315,316,317,318,319,320,321,322,323,324,325,326,327,328,329,330,331,332,333,334,335,336,337,338,339,340,341,342,346,347,343,344,345,359,360,348,349,350,351,352,353,354,355,356,357,358,361,362,363,364,376,365,366,367,368,369,370,371,372,373,374,375,377,378,379,380,381,382,383,384,385,386,387,388,389,390,391,392,393,394,395,396,397,398,399,400,401,402,403,531,532,533,534,535,536,537,538,539,540,541,542,543,544,545,546,404,405,406,407,408,409,410,411,412,413,414,415,416,417,418,419,420,424,425,426,427,428,429,430,431,421,422,423,432,433,434,435,436,437,438,439,440,441,442,443,444,445,446,447,448,449,450,451,452,453,454,455,456,457,458,459,460,461,462,463,464,465,466,467,468,469,470,471,472,473,474,475,476,477,478,479,480,481,482,483,484,485,486,487,488,489,490,491,492,493,494,495,496,497,498,499,500,501,502,503,504,505,506,507,508,509,510,511,512,513,514,515,516,517,518,519,520,521,522,523,524,525,526,527,528,529,530,547,548,549,550,551,552,553,554,555,556,557,566,567,568,569,558,559,560,561,562,563,564,565,570,571,573,574,575,576,577,578,579,580,581,582,583,584,585,572; frame align on; conv ?ItfBuildCallInterf@@YIXPAVTuple@@PAUtagBV@@IPAUtagSYM@@PAUtagBLOCK@@@Z dead=3; prio _t$1 448; prio _sym$1#6 464; prio _end$1 465; prio _bv$1 466
unsigned ComputeReachesAndAliases(tagFUNC *func, tagBLOCK *block, unsigned scopeCount)
{
    unsigned top = 0;
    SCOPESTACK *scopes = (SCOPESTACK *)getmem(8, scopeCount * sizeof(SCOPESTACK));
    scopes[0].sym = tls_0.scopeSyms;
    scopes[0].pas = 7;
    SbvSetBit(tls_0.modeOne, 8);
    SbvSetBit(tls_0.modeTwo, 9);
    unsigned nextPas = 10;
    OpTuple *ehTuple;                           // the last instruction that opened an asynchronous scope

    for (; block; block = block->next) {
        tagBV *bv = block->in;
        OpTuple *next;
        for (OpTuple *t = static_cast<OpTuple *>(block->first); ; t = next) {
            next = t->Next();
            tls_0.lineInFunction = t->line;
            if (Read_line(t))
                tls_0.line = t->line + tls_0.function->firstLine;

            if (t->flags & 1) {
                if (t->opcode == OP_ASSIGN) {
                    OpTuple *dst = t->dst;
                    if ((dst->kind == KIND_SYM || dst->kind == KIND_REG) && Read_root(Read_sym(dst))->symbol) {
                        tagSYM *sym = SymAgain(dst);
                        tagSYM *root = sym->root;
                        tagSYMBOL *symbol = root->root->symbol;
                        if (!(symbol && symbol->kind == 1 && StorageOf(symbol) == 1 && !symbol->owner) &&
                            IsTag(root->symbol))
                            TagDefinitions(t, sym, bv);
                    }
                }

                if (t->opcode == OP_ASM) {
                    tls_0.hasBarrier = 1;
                    for (OpTuple *dst = t->dst; dst; dst = dst->Next()) {
                        if (dst->definition) {
                            DEFINFO *def = &tls_0.definitions[dst->definition];
                            def->pas = AddToList(def->pas, tls_0.unknown, 8);
                            def->pas = AddToList(def->pas, scopes[top].sym, 8);
                            UpdateReaching(dst, bv);
                        }
                    }
                    tagASMINFO *info = NewAsmInfo();
                    for (OpTuple *inner = t->inlineList; inner; inner = inner->Next()) {
                        if (!(inner->flags & 1))
                            continue;
                        for (OpTuple *src = inner->src; src; src = src->Next()) {
                            tagSYM *sym;
                            switch (src->kind) {
                            case KIND_SYM:
                            case KIND_ADDRESS:
                                sym = src->sym;
                                break;
                            case KIND_INDIR:
                            case KIND_MEMREF:
                                sym = src->indirect;
                                break;
                            default:
                                continue;
                            }
                            if (sym && sym->kind != 3)
                                info->read = AddToList(info->read, sym->root, 0);
                        }
                        if (inner->kind == KIND_CALL)
                            AdjustAsmInfoForCall(inner, info);
                        for (OpTuple *dst = inner->dst; dst; dst = dst->Next()) {
                            tagSYM *sym;
                            switch (dst->kind) {
                            case KIND_SYM:
                                sym = dst->sym;
                                break;
                            case KIND_MEMREF:
                                sym = dst->indirect;
                                break;
                            default:
                                continue;
                            }
                            if (sym && sym->kind != 3)
                                info->written = AddToList(info->written, sym->root, 0);
                        }
                    }
                    // Invented: a loop that runs once. The original has padding here as in front of a loop, and c2 leaves
                    // it for a loop whose test it folds late. Which loop stood here is not known.
                    for (bool first = true; first; first = false) {
                        Tuple::AppendDstSymSet(t, tls_0.pasCount);
                        info->writtenPas = tls_0.pasCount++;
                    }
                    Tuple::AppendSrcSymSet(t, tls_0.pasCount);
                    info->readPas = tls_0.pasCount++;
                    info->scope = scopes[top].sym;
                    LinkAsmInfo(info);
                    continue;
                }

                if (t->opcode == 0x528 && CGnodes.value && !tls_0.withoutSummaries) {
                    OpTuple *src = t->src;
                    if (Read_kind(src) == KIND_SYM) {
                        if (src->sym->flags & 8) {
                            tagBV *defs = SymReachingDefs(src->sym, bv);
                            SbvOr(tls_0.field_ec88, defs);
                            SbvFree(defs);
                        }
                    } else if (IsSymLeaf(t->src) && Read_definition(src->sym)) {
                        tagSYM *last;
                        int flagged = 0;
                        GetUserVarsAux(SymAgain(src), bv, &last, &tls_0.field_ec88, &flagged);
                    }
                }

                for (unsigned pass = 0; pass < 2; ++pass) {
                    OpTuple *leaf = pass == 0 ? t->dst : t->src;
                    tls_0.side = pass + 1;
                    for (; leaf; leaf = leaf->Next()) {
                        if (IsIndirLeaf(leaf)) {
                            if (!leaf->src) {
                                leaf->pasIndex = scopes[top].pas;
                            } else {
                                unsigned pas;
                                if (leaf->pasIndex == 1)
                                    pas = scopes[top].pas + 1;
                                else if (leaf->pasIndex == 2)
                                    pas = scopes[top].pas + 2;
                                else
                                    pas = scopes[top].pas;
                                leaf->pasIndex = IndirPas(leaf, bv, pas, block);
                            }
                            if ((leaf->operandFlags & 0x200) && !tls_0.mergeAliases) {
                                if (leaf->pasIndex < tls_0.firstSymbolPas) {
                                    if (!tls_0.volatileSymbolPas)
                                        tls_0.volatileSymbolPas = tls_0.pasCount++;
                                    leaf->pasIndex = tls_0.volatileSymbolPas;
                                } else if (leaf->pasIndex >= tls_0.firstIndirect) {
                                    PasMapping *map = tls_0.volatilePas;
                                    while (map && map->from != leaf->pasIndex)
                                        map = map->next;
                                    if (map) {
                                        leaf->pasIndex = map->to;
                                    } else {
                                        map = (PasMapping *)getmem(8, sizeof(PasMapping));
                                        map->from = leaf->pasIndex;
                                        map->to = tls_0.pasCount;
                                        map->next = tls_0.volatilePas;
                                        tls_0.volatilePas = map;
                                        unsigned fresh = tls_0.pasCount;
                                        tls_0.pasCount = fresh + 1;
                                        leaf->pasIndex = fresh;
                                    }
                                }
                            }
                        }
                        if ((IsIndirLeaf(leaf) || leaf->kind == KIND_SYM) && (leaf->operandFlags & 0x100)) {
                            if (pass == 0)
                                Tuple::AppendSrcSymSet(t, tls_0.volatileSet)->operandFlags |= 0x100;
                            Tuple::AppendDstSymSet(t, tls_0.volatileSet)->operandFlags |= 0x100;
                        }
                    }
                }
                tls_0.side = 3;

                // What the instruction does. `continue` in here goes on with the kills and definitions behind the block.
                do {
                    if (t->kind == KIND_CALL) {
                        ItfBuildCallInterf(t, bv, scopes[top].pas, scopes[top].sym, block);
                        if (!WpaTupIsRestrictCall(t))
                            SetWorstPasForTrackingDef(t, scopes[top].sym);
                        continue;
                    }
                    if (t->kind == KIND_INTRINSIC) {
                        unsigned short intrin = t->intrinNum;
                        SetWorstPasForTrackingDef(t, scopes[top].sym);
                        if (Intrin_attrs[t->intrinNum].flags & 0x200000000) {
                            // It writes the parameters whose address is not taken.
                            for (SymChunk *chunk = tls_0.symTable->head; chunk; chunk = chunk->next) {
                                for (tagSYM *sym = chunk->symbols; sym < chunk->end; ++sym) {
                                    if (sym->kind == SYM_FREE || sym != sym->root || !sym->symbol || (sym->flags & 2))
                                        continue;
                                    if (sym->kind == 4 || sym->kind == 5) {
                                        Tuple::AppendDst(t, NewSym(sym->type, sym));
                                        Tuple::AppendSrcSymSet(t, PasIndexOf(sym->symbol));
                                    }
                                }
                            }
                        }
                        if (Intrin_attrs[intrin].flags & 0x10000)
                            for (OpTuple *dst = t->dst; dst; dst = dst->Next())
                                ItfSimulateAssignEffect(dst, t->src, scopes, top, bv);
                        if (Intrin_attrs[intrin].flags & 0x20000)
                            for (OpTuple *dst = t->dst; dst; dst = dst->Next())
                                ItfSimulateAssignEffect(dst, t->src->next, scopes, top, bv);

                        // The operands through which it reads, and those through which it writes.
                        int readsAll = (int)Intrin_attrs[intrin].flags & 0x1000;
                        if (Intrin_attrs[intrin].flags & 0x100) {
                            if (!readsAll)
                                Tuple::AppendSrc(t, NewSymSet(AddressPasInline(Read_src(t), bv, scopes[top].pas, block)));
                            else
                                ProcessOprGoingGlobal(t->src, bv);
                        }
                        if (Intrin_attrs[intrin].flags & 0x200) {
                            if (!readsAll)
                                Tuple::AppendSrc(t, NewSymSet(AddressPasInline(t->src->Next(), bv, scopes[top].pas,
                                                                              block)));
                            else
                                ProcessOprGoingGlobal(t->src->next, bv);
                        }
                        if (Intrin_attrs[intrin].flags & 0x400) {
                            if (!readsAll)
                                Tuple::AppendSrc(t, NewSymSet(AddressPasInline(t->src->Next()->Next(), bv,
                                                                              scopes[top].pas, block)));
                            else
                                ProcessOprGoingGlobal(t->src->next->next, bv);
                        }
                        if (Intrin_attrs[intrin].flags & 0x20000000) {
                            if (!readsAll)
                                Tuple::AppendSrc(t, NewSymSet(AddressPas(t->src->Next()->Next()->Next(), bv,
                                                                        scopes[top].pas, block)));
                            else
                                ProcessOprGoingGlobal(t->src->next->next->next, bv);
                        }
                        int writesAll = (int)Intrin_attrs[intrin].flags & 0x2000;
                        if (Intrin_attrs[intrin].flags & 0x800) {
                            if (!writesAll)
                                Tuple::AppendDst(t, NewSymSet(AddressPas(Read_src(t), bv, scopes[top].pas, block)));
                            else
                                ProcessOprGoingGlobal(t->src, bv);
                        }
                        if (Intrin_attrs[intrin].flags & 0x4000) {
                            if (!writesAll)
                                Tuple::AppendDst(t, NewSymSet(AddressPas(t->src->Next(), bv, scopes[top].pas, block)));
                            else
                                ProcessOprGoingGlobal(t->src->next, bv);
                        }
                        if (Intrin_attrs[intrin].flags & 0x8000) {
                            if (!writesAll)
                                Tuple::AppendDst(t, NewSymSet(AddressPas(t->src->Next()->Next(), bv, scopes[top].pas,
                                                                        block)));
                            else
                                ProcessOprGoingGlobal(t->src->next->next, bv);
                        }
                        if (Intrin_attrs[intrin].flags & 0x40000000) {
                            if (!writesAll)
                                Tuple::AppendDst(t, NewSymSet(AddressPas(t->src->Next()->Next()->Next(), bv,
                                                                        scopes[top].pas, block)));
                            else
                                ProcessOprGoingGlobal(t->src->next->next->next, bv);
                        }
                        if (readsAll)
                            Tuple::AppendSrc(t, Tuple::MakeSymSet(scopes[top].pas));
                        if (writesAll)
                            Tuple::AppendDst(t, Tuple::MakeSymSet(scopes[top].pas));
                        if (Intrin_attrs[intrin].flags & 0x200200000) {
                            tls_0.hasBarrier = 1;
                            ItfAddRestrictUserVarDerefSideEffectBarrier(t, bv, scopes[top].pas, block);
                        }

                        switch (intrin) {
                        case 0x15f: case 0x162: case 0x20e: case 0x218: case 0x5d0:
                            if (tls_0.safeGlobals->members)
                                Tuple::AppendSrc(t, Tuple::MakeSymSet(tls_0.safePas));
                            break;
                        case 0x15e: case 0x164: case 0x165:
                        case 0x16a: case 0x16b: case 0x16c: case 0x16d: case 0x16e: case 0x16f: case 0x170:
                        case 0x172: case 0x173: case 0x219: case 0x325: case 0x61b: case 0x688:
                            if (tls_0.safeGlobals->members) {
                                Tuple *set = Tuple::MakeSymSet(tls_0.safePas);
                                Tuple::AppendDst(t, set);
                                Tuple::AppendSrc(t, set);
                            }
                            break;
                        case 0x5fd:
                            ItfBuildCallInterf(t, bv, scopes[top].pas, scopes[top].sym, block);
                            break;
                        case 0xdb: case 0x324: case 0x5f9:
                            if (tls_0.safeGlobals->members)
                                Tuple::AppendDst(t, Tuple::MakeSymSet(tls_0.safePas));
                            break;
                        case 0xdd:
                            for (OpTuple *src = t->src->Next(); src; src = src->Next())
                                if (IsSymLeaf(src) && Read_definition(src->sym))
                                    ProcessOprGoingGlobal(src, bv);
                            break;
                        case 0x7a8: case 0x7a9: case 0xb66:
                        case 0xb6a: case 0xb6b: case 0xb6c: case 0xb6d: case 0xb6e: case 0xb6f: case 0xb70: case 0xb71:
                        case 0xb72: case 0xb73: case 0xb74: case 0xb75: case 0xb76: case 0xb77: case 0xb78: case 0xb79:
                            Tuple::AppendDst(t, Tuple::MakeSymSet(1));
                            Tuple::AppendSrc(t, Tuple::MakeSymSet(1));
                            tls_0.unknownEffect = 1;
                            break;
                        case 0x791:
                            Tuple::AppendDst(t, Tuple::MakeSymSet(5));
                            break;
                        case 0x17f: case 0x7eb: case 0x7ec:
                            Tuple::PrependDst(t, NewSymSet(1));
                            Tuple::PrependSrc(t, Tuple::MakeSymSet(1));
                            tls_0.unknownEffect = 1;
                            break;
                        case 0xb94: {
                            // A local unwind: it runs the __finally blocks between here and the target.
                            OpTuple *entry = t->Prev();
                            while (entry && entry->opcode != 0x56d)
                                entry = entry->Prev();
                            tagSEHINFO *info = entry->tryInfo;
                            int level = t->src->sym->definition->src->label->tryLevel;
                            while (info && info->level > level) {
                                if (info->handler == 2) {
                                    tagASMINFO *sets = NewAsmInfo();
                                    OpTuple *first = info->handlerLabel->label, *last = info->endLabel->label;
                                    BuildTupleListPointsAtSets(first, last, 0, 1, 1,
                                                               sets, true);
                                    Tuple::AppendSrcSymSet(t, tls_0.pasCount);
                                    sets->readPas = tls_0.pasCount++;
                                    Tuple *landing = Tuple::MakeExcept(0x576, g_103e7a9c);
                                    InsertAfter(t->src->sym->definition->src->label->label, landing);
                                    Tuple::AppendDst(landing, Tuple::MakeSymSet(tls_0.pasCount));
                                    sets->writtenPas = tls_0.pasCount++;
                                    sets->scope = scopes[top].sym;
                                    LinkAsmInfo(sets);
                                    unsigned pas = scopes[top].pas;
                                    Tuple::AppendDstSymSet(landing, pas);
                                    Tuple::AppendSrcSymSet(t, pas);
                                }
                                info = FindTry(tls_0.tries, info->parent);
                            }
                            break;
                        }
                        case 0xbb3: case 0xbb4:
                            Tuple::AppendSrc(t, Tuple::MakeSymSet(tls_0.volatileSet));
                            Tuple::AppendDst(t, Tuple::MakeSymSet(tls_0.volatileSet));
                            break;
                        case 0xbb2:
                            for (OpTuple *src = t->src; src; src = src->Next()) {
                                if (IsSymLeaf(src) && Read_definition(src->sym) && (src->sym->flags_b & 0x20)) {
                                    unsigned pas = AddressPas(src, bv, scopes[top].pas, block);
                                    Tuple::AppendDstSymSet(t, pas);
                                    Tuple::AppendSrcSymSet(t, pas);
                                }
                            }
                            break;
                        case 0xba0:
                            if (Read_definition(t->dst)) {
                                OpTuple *src = t->src;
                                DEFINFO *def = &tls_0.definitions[Read_definition(t->dst)];
                                if (IsSymLeaf(src) && Read_definition(src->sym) &&
                                    ProcessOprBeingTracked(Read_src(src->sym->definition), bv, def)) {
                                    def->pas = AddToPas(def->pas, tls_0.unknown, 8);
                                    def->pas = AddToPas(def->pas, scopes[top].sym, 8);
                                }
                            }
                            break;
                        }
                        continue;
                    }
                    if (t->kind == KIND_EXCEPT) {
                        tagASMINFO *info = 0;
                        bool done = true;
                        switch (t->opcode) {
                        case 0x57a: {
                            // The run of scope ends without a result is replaced by one instruction for all.
                            Tuple *end = Tuple::MakeExcept(0x577, g_103e7a9c);
                            InsertBefore(t, end);
                            OpTuple *old = t;
                            t = static_cast<OpTuple *>(end);
                            while (old->opcode == 0x57a && !old->dst) {
                                next = old->Next();
                                SetAsynchronousEhPas(end, bv, Read_info(old->except), scopes[top]);
                                Unlink(old);
                                Tuple::Free(old);
                                old = next;
                            }
                            if (!old->dst)
                                break;
                            if (tls_0.ehState)
                                Tuple::AppendDst(old, Tuple::MakeSymSet(
                                    IndirPasAux(tls_0.ehState, bv, scopes[top].pas, block, 0)));
                            t = old;
                            // and on into the next case
                        }
                        case 0x581:
                            done = AddAsynchronousPas(func, t, bv, scopes[top]);
                            break;
                        case 0x579:
                            if (Read_info(t->except)->scope && ((func->flags & 0x20) || (Read_info(t->except)->flags & 0x1000)))
                                ItfProcessFunclet(t, bv, scopes, top);
                            if (!(func->flags & 0x20) && t->except->scopeKind == 4) {
                                SetAsynchronousEhPas(t, bv, Read_info(t->except), scopes[top]);
                                ehTuple = t;
                            }
                            break;
                        case 0x57e: {
                            tagSYMBOL *object = t->except->type->object;
                            if (func->flags & 0x20) {
                                if (object)
                                    Tuple::AppendDst(t, Tuple::MakeSymSet(SSGetPASIndex(object)));
                            } else {
                                info = NewAsmInfo();
                                OpTuple *first = t->except->record->first;
                                OpTuple *last = first->except->record->catches->endLabel->label;
                                BuildTupleListPointsAtSets(first, last, 0, 1, 0,
                                                           info, true);
                                if (object)
                                    info->written = AddToPas(info->written, SSGetBESym(object)->root, 0);
                                Tuple::AppendDst(t, Tuple::MakeSymSet(tls_0.pasCount));
                                info->writtenPas = tls_0.pasCount++;
                                info->scope = scopes[top].sym;
                                LinkAsmInfo(info);
                            }
                            if (tls_0.wvm) {
                                int number = t->except->parameter;
                                if (!Read_filter(Read_type(t->except)) && number > 0)
                                    AppendLocalSet(t, tls_0.arguments[number - 1]);
                                else if (!Read_filter(Read_type(t->except)) && number < 0)
                                    AppendLocalSet(t, *(tls_0.localsEnd - (number + 1)));
                            }
                            break;
                        }
                        case 0x56f: case 0x571: case 0x573: case 0x586: {
                            if (t->opcode == 0x56f && Read_filterVar(t->except)) {
                                tagSYM *var = SymMakeUserVar(Read_filterVar(t->except));
                                info = NewAsmInfo();
                                info->written = AddToPas(info->written, var, 0);
                                Tuple::AppendDst(t, Tuple::MakeSymSet(tls_0.pasCount));
                                info->writtenPas = tls_0.pasCount++;
                                info->scope = scopes[top].sym;
                                LinkAsmInfo(info);
                            }
                            info = NewAsmInfo();
                            Tuple *first = IsWholeFunctionEh(func) ? t->except->record->first : t->except->first;
                            BuildTupleListPointsAtSets(first, t, 0, 1, 0, info, true);
                            Tuple::AppendDst(t, Tuple::MakeSymSet(tls_0.pasCount));
                            info->writtenPas = tls_0.pasCount++;
                            info->scope = scopes[top].sym;
                            LinkAsmInfo(info);
                            break;
                        }
                        case 0x570: case 0x587: {
                            info = NewAsmInfo();
                            Tuple *first;
                            if (IsWholeFunctionEh(func))
                                first = t->except->record->body->label->label->next;
                            else
                                first = FindNextInstr(t->except->beginLabel->label);
                            BuildTupleListPointsAtSets(first, t, 0, 1, 1, info, true);
                            Tuple::AppendDst(first, Tuple::MakeSymSet(tls_0.pasCount));
                            SbvSetBit(tls_0.asmSets, tls_0.pasCount);
                            info->readPas = tls_0.pasCount++;
                            info->scope = scopes[top].sym;
                            info->next = tls_0.asmInfo;
                            if (t->opcode == 0x570 && (t->except->flags & 2)) {
                                Tuple::AppendSrc(t, Tuple::MakeSymSet(tls_0.pasCount));
                                info->writtenPas = tls_0.pasCount++;
                                info->scope = scopes[top].sym;
                                info->next = tls_0.asmInfo;
                            }
                            tls_0.asmInfo = info;
                            Tuple::AppendSrcSymSet(t, scopes[top].pas);
                            break;
                        }
                        case 0x57d: {
                            info = NewAsmInfo();
                            for (CatchLink *link = t->except->record->catches; link; link = link->next)
                                if (link->object)
                                    info->written = AddToPas(info->written, SSGetBESym(link->object)->root, 0);
                            if (info->written) {
                                Tuple::AppendDst(t, Tuple::MakeSymSet(tls_0.pasCount));
                                info->writtenPas = tls_0.pasCount++;
                                info->scope = scopes[top].sym;
                                LinkAsmInfo(info);
                            }
                            break;
                        }
                        default:
                            done = false;
                            break;
                        }
                        if (info && info->writtenPas)
                            SbvSetBit(tls_0.asmSets, info->writtenPas);
                        if (done)
                            continue;
                    } else if (t->opcode == 0x528 && !(func->flags & 0x20) && tls_0.asynchronousEh) {
                        SetAsynchronousEhPas(t, bv, Read_info(ehTuple->except), scopes[top]);
                        continue;
                    }

                    for (OpTuple *dst = t->dst; dst; dst = dst->Next()) {
                        if ((!IsSymLeaf(dst) || !dst->sym->definition) &&
                            (!dst->definition || (dst->kind == KIND_SYM && IsUsedUnaliasedGlobal(dst->sym->symbol))))
                            for (OpTuple *src = t->src; src; src = src->Next())
                                ProcessOprGoingGlobal(src, bv);
                        if (!dst->definition)
                            continue;
                        DEFINFO *def = &tls_0.definitions[dst->definition];
                        int unknown = 0;
                        if (t->opcode == OP_ASSIGN && t->src->kind == KIND_CONST && t->src->value) {
                            unknown = 1;
                        } else {
                            if (t->opcode == OP_ASSIGN && dst->kind == KIND_SYM &&
                                (IsUserRestrict(dst->sym) ||
                                 (WpaSymCanBeRestrict(Read_sym(dst)) && !SSGetIsWpaNoRestrict(dst->sym->root->symbol))))
                                def->pas = AddToPas(def->pas, dst->sym->sets->target->root, 8);
                            for (OpTuple *src = t->src; src; src = src->Next()) {
                                int only = 1;
                                int tracked = ProcessOprBeingTrackedAux(src, bv, def, 1, &only);
                                if (only && def->pas && def->pas->sym->kind != SYM_SCOPE) {
                                    if (def->defs)
                                        SbvFreeList(def->defs);
                                } else if (tracked) {
                                    unknown = 1;
                                }
                            }
                        }
                        if (dst->sym->flags_a & 0x10)
                            for (OpTuple *src = t->src; src; src = src->Next())
                                ProcessOprGoingGlobal(src, bv);
                        if (unknown) {
                            def->pas = AddToPas(def->pas, tls_0.unknown, 8);
                            def->pas = AddToPas(def->pas, scopes[top].sym, 8);
                        }
                    }
                } while (0);

                for (OpTuple *dst = t->dst; dst; dst = dst->Next())
                    if (dst->definition)
                        UpdateReaching(dst, bv);
                if (ItfInstrNeedLeafPasIndexMerging(t))
                    ItfMergeLeafPasIndices(t);
            } else if (t->kind == KIND_PRAGMA) {
                if (t->opcode == OP_SCOPE_BEGIN) {
                    // A scope with locals whose address is taken gets a points-at set of its own, which holds them and
                    // those of the scopes around it.
                    tagPAS *members = 0;
                    for (ScopeLocal *local = t->locals; local; local = local->next) {
                        if (SSGetBESym(local->symbol) && (SSGetBESym(local->symbol)->flags & 2)) {
                            tagPAS *member = (tagPAS *)getmem(0, sizeof(tagPAS));
                            member->sym = SSGetBESym(local->symbol);
                            member->next = members;
                            members = member;
                        }
                    }
                    if (members) {
                        tagSYM *scope = (tagSYM *)getmem(0, sizeof(tagSYM));
                        scope->kind = SYM_SCOPE;
                        scope->members = members;
                        scope->outerScope = tls_0.scopeSyms;
                        tls_0.scopeSyms = scope;
                        for (tagPAS *outer = scopes[top].sym->members; outer; outer = outer->next) {
                            tagPAS *member = (tagPAS *)getmem(0, sizeof(tagPAS));
                            member->sym = outer->sym;
                            member->next = scope->members;
                            scope->members = member;
                        }
                        ++top;
                        scopes[top].sym = scope;
                        scopes[top].pas = nextPas;
                        SbvSetBit(tls_0.modeOne, nextPas + 1);
                        SbvSetBit(tls_0.modeTwo, nextPas + 2);
                        nextPas += 3;
                    }
                } else if (t->opcode == OP_SCOPE_END) {
                    for (ScopeLocal *local = t->locals; local; local = local->next) {
                        if (SSGetBESym(local->symbol) && (SSGetBESym(local->symbol)->flags & 2)) {
                            --top;
                            break;
                        }
                    }
                }
            }
            if (t == block->last)
                break;
        }
        SbvFree(bv);
        block->in = 0;
        SbvFree(block->gen);
        block->gen = 0;
        SbvFree(block->kill);
        block->kill = 0;
        SbvFree(block->out);
        block->out = 0;
    }

    if (((Read_flags(tls_0.function) & 0x200000) || (Read_flags(tls_0.function) & 0x800000)) && tls_0.exits && tls_0.ehState) {
        tagSYM *state = tls_0.ehState;
        tagASMINFO *info = NewAsmInfo();
        info->read = AddToPas(info->read, state->root, 0);
        info->readPas = tls_0.pasCount;
        info->scope = tls_0.scopeSyms;
        LinkAsmInfo(info);
        do {
            Tuple::AppendSrcSymSet(tls_0.exits->tuple, tls_0.pasCount);
            tls_0.exits = tls_0.exits->next;
        } while (tls_0.exits);
        ++tls_0.pasCount;
    }
    if (MscInitializerOptsAreAllowed(func)) {
        tagBV *none = tls_0.vectors[8];
        if (none) {
            tls_0.vectors[8] = none->nextFree;
            none->head = 0;
        } else {
            none = (tagBV *)getmem(8, sizeof(tagBV));
        }
        none->pool = 8;
        ItfBuildCallInterf(tls_0.initializerCall, none, 7, 0, 0);
    }
    return nextPas;
}
