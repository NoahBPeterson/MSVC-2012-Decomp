// build: ltcg
// The vectoriser's last look at a loop, for one vector width: has every instruction in it a vector form, and do its
// statements agree on one element type? When not, the diagnostic with the reason is queued.
#include <map>
#include <intrin.h>
#include "pool.h"

struct tagFUNC;
struct tagLOOP;
struct tagBLOCK;
struct DoLoop;
struct MemoryReference;
enum tagMEMPOOL { MEMPOOL_9 = 9 };
enum ISA_AVAILABILITY { ISA_NONE, ISA_SSE2 };
enum { TUPLE_IS_INSTR = 1 };            // Tuple::flags
enum { KIND_REG = 1, KIND_SYM = 2, KIND_CALL = 0xe, KIND_BRANCH = 0x11, KIND_ENTRY = 0x17, KIND_DO_LOOP = 0x1f };

class TupleType {
public:
    union {
        unsigned bits;
        struct { unsigned : 12, base : 5; };
        struct { unsigned short size : 12; };
    };
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline bool operator==(const TupleType &other) const 
    {
        // the original makes a whole int of the result (xor, sete) and tests its low byte
        int equal = bits == other.bits;
        unsigned char low = (unsigned char)equal;
        __assume(low <= 1);
        return low;
    }
};

struct SymBase {
    char field_0[0x10];
    struct tagSYM *next;                // more than one symbol shares the storage
};

struct tagSYM {
    char field_0[8];
    unsigned char regClass;             // 8
    char field_9[3];
    SymBase *base;                      // 0xc
    char field_10[8];
    class Tuple *def;                   // 0x18: the only definition
    int field_1c;
    unsigned number;                    // 0x20
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e, condition;
    TupleType type;                     // 0x10
    union { unsigned ssaBits; MemoryReference *memory; };       // 0x14: SSA number * 4 + 2 bits, or what a load reads
    Tuple *prev;                        // of an operand: its definition; of a definition: its instruction
    unsigned operandFlags;
    int field_20;
    tagSYM *sym;                        // 0x24
    union { tagBLOCK *block; tagSYM *reg; };
    tagBLOCK *statement;                // 0x2c
    Tuple *src;
    Tuple *dst;
    int field_38;
    DoLoop *info;                       // 0x3c: of a loop's tuple
    int field_40, field_44;
    unsigned short intrinNum;           // 0x48
};

// What a memory operation refers to.
struct MemoryReference {
    char field_0[0xc];
    Tuple *base;                        // 0xc
    char field_10[0x23];
    bool field_33;
};

// A statement of a loop is a basic block here.
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *first;                       // 0x1c: its marker
    Tuple *last;                        // 0x20
    char field_24[0x88];
    Tuple *loop;                        // 0xac: the DO loop it stands in
};

// The record behind the tuple of a DO loop.
struct DoLoop {
    char field_0[0x20];
    Tuple *iv;                          // 0x20
    Tuple *body;                        // 0x24: the marker of the first statement
    int field_28;
    Tuple *exit;                        // 0x2c
    char field_30[0x70];
    TupleType elementType;              // 0xa0
    char field_a4[0xf];
    bool field_b3;                      // no data dependences known
    char field_b4[0x30];
    bool field_e4;                      // low trip count
};

struct tagBV {
    int field_0;
    unsigned char pool;
};

struct _message {
    unsigned id;
    unsigned short *text;
};
extern _message __MSGTAB[];
extern unsigned short g_100163bc[];     // L""
extern unsigned short g_1002d408[];     // L" %s"
extern unsigned short g_100176d8[];     // L"\n"
extern unsigned short *g_1001d9e4[];   // the reasons in words: the table at 0x1001d908 from its entry WHY_BRANCH on
void preload_msgs();

// The reasons, as places in the table of words. The documented number of each is given at its use.
enum LUR_ANALYSIS_RESULT {
    WHY_BRANCH = 55, WHY_CONTROL_FLOW, WHY_CONVERT, WHY_INSTRUCTION, WHY_INTRINSIC, WHY_SHIFT, WHY_SHIFT_AMOUNT,
    WHY_SCALAR_EXPANSION, WHY_REDUCTION, WHY_REDUCTION_OPCODE,
    WHY_CALL = 66, WHY_BACK_EDGE, WHY_NO_DEPENDENCES, WHY_UNTRACKED, WHY_VARIANT_BASE, WHY_MEMORY_WIDTH,
    WHY_CONSTANT_MEMORY, WHY_NO_COMPUTATION, WHY_EMPTY,
    WHY_TRIP_COUNT = 78, WHY_SIZES, WHY_VECTOR_TYPE, WHY_MULTIBYTE = 82, WHY_ASSIGNMENT = 84,
    WHY_SSE2_ONLY = 89, WHY_SIZE = 92
};

static __forceinline unsigned short *MessageText(unsigned id)
{
    preload_msgs();
    _message *entry = __MSGTAB;
    while (entry->id && entry->id != id)
        ++entry;
    unsigned short *text = entry->text;
    return text ? text : g_100163bc;
}

class VectorizerDiagnosticManager {
public:
    char field_0[0xc];
    unsigned level;                     // 0xc
    void __cdecl QueueDiagnostic(unsigned short *format, ...);
    // The original has the member of vect_diagnostic.obj in line, with the number looked up.
    __forceinline void QueueReason(Tuple *loop, LUR_ANALYSIS_RESULT why, int number)
    {
        if (!level)
            return;
        if (level <= 1)
            return;
        enqueueDiagnosticHeader(loop, 0x138a);
        QueueDiagnostic(MessageText(0x11b), number);
        if (level > 2)
            QueueDiagnostic(g_1002d408, g_1001d9e4[why - WHY_BRANCH]);
        QueueDiagnostic(g_100176d8);
    }
private:
    void enqueueDiagnosticHeader(Tuple *loop, int number);
    void enqueueDiagnosticHeader(tagLOOP *loop, int number);
};

typedef std::pair<Tuple *, Tuple *> TuplePair;
typedef std::pair<int, TuplePair> NumberedPair;
typedef std::map<int, TuplePair, std::less<int>, UTCPoolAllocator<33, NumberedPair> > CopyMap;
typedef std::_Tree<std::_Tmap_traits<int, TuplePair, std::less<int>, UTCPoolAllocator<33, NumberedPair>, false> > CopyTree;
// The library's body, written out so that it stays a call: the link sees that the key's address goes no further.
template<> __declspec(noinline) CopyTree::iterator CopyTree::find(const int &key)
{
    iterator place = lower_bound(key);
    return place == end() || key < place->first ? end() : place;
}

struct ModuleInfo { char field_0[0x398]; unsigned flags; };

// The compiler's thread-local state. The link of this file places its variables in the order of their names, and the $
// puts this one first, at offset 0, so that the offsets of its members are the original's.
struct ThreadState {
    char field_0[0x850];
    ModuleInfo *module;                 // 0x850
    char field_854[0xdd08 - 0x854];
    int favorSpeed;                     // 0xdd08
    char field_dd0c[0xf5b0 - 0xdd0c];
    VectorizerDiagnosticManager *diagnostics;   // 0xf5b0
    char field_f5b4[0x10];
    CopyMap *copies;                    // 0xf5c4
    char field_f5c8[8];
    tagBV *invariants;                  // 0xf5d0: the SSA definitions that do not change in the loop
};
extern __declspec(thread) ThreadState $_tls_0;

extern TupleType g_103f38ac, g_103f38b0, g_103f38b4;    // vector types
extern TupleType g_103f38b8;                            // no type yet
extern TupleType g_103f38c4, g_103f38c8;
extern const unsigned long RegAttrib[];

class VectorOpcodeTable {
public:
    bool exists(unsigned long key, TupleType type, int width, ISA_AVAILABILITY &isa) const;
    bool exists(unsigned long key, TupleType type, TupleType type2, int width, ISA_AVAILABILITY &isa) const;
    static unsigned long __fastcall GetOpcode(unsigned short intrinsic);
private:
    unsigned short lookup(unsigned long key, TupleType type, TupleType type2, int width, ISA_AVAILABILITY &isa) const;
};
extern const VectorOpcodeTable vectorOpcodeTable;

bool __fastcall VECT_VectorizeMemoryAccess(Tuple *t, Tuple *loop, bool *contiguous);
bool __fastcall VECT_ContiguousMemoryAccess(Tuple *t, Tuple *loop);
int VECT_CgGetMemoryOperationWidth(Tuple *t, TupleType type, int width);
bool __fastcall sub_101a3ef0(Tuple *t, Tuple *loop, bool backwardOnly);
bool __fastcall sub_10176f40(Tuple *t, Tuple *loop, Tuple **outer, Tuple **inner, Tuple **sum);
bool __fastcall sub_101a3e20(Tuple *leaf, Tuple *loop, int width, ISA_AVAILABILITY &isa);
int ItfPartialInterf(Tuple *a, Tuple *b);
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
void SbvSetBit(tagBV *bv, unsigned long bit);
tagBV *BvAllocPbv(tagMEMPOOL pool);

// Bodies of callees whose markers stand in vect/table.cpp, vect/address.cpp and vect/loop_elementtype.cpp: the link has to
// see which registers they leave alone and that the table's `this` is not read.
__declspec(noinline) bool VectorOpcodeTable::exists(unsigned long key, TupleType type, int width, ISA_AVAILABILITY &isa) const
{
    return vectorOpcodeTable.exists(key, type, type, width, isa);
}

__declspec(noinline) bool VectorOpcodeTable::exists(unsigned long key, TupleType type, TupleType type2, int width,
                                                    ISA_AVAILABILITY &isa) const
{
    unsigned short none = 0;
    unsigned short code = vectorOpcodeTable.lookup(key, type, type2, width, isa);
    return none != code;
}

__declspec(noinline) bool VECT_IsMemoryOperation(Tuple *t)
{
    if (t->opcode == 0x512)
        return true;
    if (t->opcode == 0x510 && t->dst->kind == 6)
        return true;
    return false;
}

__declspec(noinline) bool VECT_IsAddressInstruction(Tuple *t)
{
    if (VECT_IsMemoryOperation(t))
        return false;
    if (t->memory)
        return true;
    return false;
}

__declspec(noinline) TupleType __fastcall sub_10162250(TupleType a, TupleType b)
{
    TupleType result = b;
    if (b.bits == g_103f38b8.bits)
        result.bits = a.bits;
    else if ((a.bits & 0xfff) > (b.bits & 0xfff))
        result.bits = a.bits;
    return result;
}

// The reads that the original does again at every use.
static __forceinline DoLoop *InfoOf(Tuple *t) { __assume(t != 0); return t->info; }
static __forceinline Tuple *PrevOf(Tuple *t) { __assume(t != 0); return t->prev; }
static __forceinline unsigned SsaNumberOf(Tuple *t) { __assume(t != 0); return t->ssaBits >> 2; }
static __forceinline unsigned IntrinsicOf(Tuple *t) { return t->intrinNum; }
static __forceinline tagSYM *SymOf(Tuple *leaf) { __assume(leaf != 0); return leaf->sym; }
static __forceinline unsigned char KindOf(Tuple *t) { unsigned char kind = t->kind; __assume(t != 0); return kind; }

static __forceinline int KindMask(int kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline int IsSym(Tuple *leaf) { return KindMask(KindOf(leaf), 6); }

static __forceinline tagBLOCK *NextStatement(tagBLOCK *statement)
{
    if (KindOf(PrevOf(statement->last)) == KIND_DO_LOOP)
        return PrevOf(statement->last)->next->block;
    return statement->next;
}

static __forceinline bool IsFixedReg(Tuple *leaf)
{
    return KindOf(leaf) == KIND_REG && leaf->reg && leaf->reg->regClass == KindOf(leaf) && (RegAttrib[leaf->reg->number] & 4);
}

// Does nothing in the loop write to the base?
static __forceinline bool IsUnchanged(Tuple *base, Tuple *loop)
{
    bool invariant = true;
    for (Tuple *t = InfoOf(loop)->body; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR && !t->memory) {
            for (Tuple *dst = t->dst; dst; dst = dst->next)
                if (ItfPartialInterf(dst, base))
                    invariant = false;
        }
    }
    return invariant;
}

static __forceinline bool HasDefinition(Tuple *base)
{
    return (KindMask(KindOf(base), 6) || KindMask(KindOf(base), 0x60)) && !IsFixedReg(base) && base->prev
        && base->prev->ssaBits & ~3;
}

static __forceinline bool IsDefinedIn(Tuple *base, Tuple *loop)
{
    Tuple *instr = PrevOf(base->prev);
    return instr->kind != KIND_ENTRY && instr->statement->loop == loop;
}

static __forceinline bool IsVariant(Tuple *base, Tuple *loop)
{
    if (HasDefinition(base)) {
        if (!IsDefinedIn(base, loop))
            return false;
    } else if (IsUnchanged(base, loop)) {
        return false;
    }
    return true;
}

// Is the leaf the loop's induction variable, or a use of it?
static __forceinline bool IsInductionUse(Tuple *leaf, Tuple *loop, DoLoop *current)
{
    if (leaf == current->iv)
        return true;
    if (!IsSym(leaf))
        return false;
    if (IsSym(leaf) && SymOf(leaf)->def)
        return false;
    if (!leaf->prev || !leaf->prev->prev)
        return false;
    if (KindOf(PrevOf(leaf->prev)) != KIND_DO_LOOP)
        return false;
    return PrevOf(leaf) == InfoOf(PrevOf(PrevOf(leaf)))->iv && InfoOf(loop)->iv == PrevOf(leaf);
}

static __forceinline CopyMap *Copies() { return *(CopyMap *volatile *)&$_tls_0.copies; }

static __forceinline bool IsSource(Tuple *t, Tuple *leaf)
{
    for (Tuple *src = t->src; src; src = src->next) {
        if (src == leaf)
            return true;
    }
    return false;
}

static __forceinline bool IsInvariantDef(Tuple *def)
{
    return def->ssaBits >> 2 && SbvTestBit($_tls_0.invariants, def->ssaBits >> 2);
}

#define FAIL(why, number)                                                                                                   \
    do {                                                                                                                    \
        $_tls_0.diagnostics->QueueReason(loop, why, number);                                                                \
        return false;                                                                                                       \
    } while (0)

// @ 0x101e8af0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,90,87,88,89,126,127,128,129,130,131,91,92,93,94,95,96,97,98,99,100,101,102,103,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118,119,120,121,122,123,124,125,132,133,134,135,136,137,319,320,321,322,323,138,139,140,141,142,143,144,145,146,147,148,149,150,151,152,153,154,155,156,157,158,159,160,161,162,163,164,165,166,167,168,169,170,171,172,173,174,175,176,177,178,179,180,181,182,183,184,185,186,187,188,189,190,191,192,193,194,195,196,197,198,199,200,201,202,203,204,205,206,207,208,209,210,211,212,213,214,215,216,217,218,219,220,221,222,223,224,225,226,227,228,229,230,231,232,233,234,235,236,237,238,239,240,241,242,243,244,245,246,247,248,249,250,251,252,253,254,255,256,257,258,259,260,261,262,263,264,265,266,267,268,269,270,271,272,273,274,275,276,277,278,279,280,281,282,283,284,285,286,287,288,289,290,291,292,293,294,295,296,297,298,299,300,301,302,303,304,305,306,307,308,309,310,311,312,313,314,315,316,317,318,324,325,326,327,328,329,330,331,332,333,334,335,336,337,338,339,340,341,342,343,344,345,346,347,348,349,350,351,352,353,354,355,356,357,358,359,360,361,362,363,364,365,366,367,368,369,370,371,372,373,374,375,376,377,378,379,380,381,382,383,384,385,386,387,388,389,390,391,432,433,434,435,436,392,393,394,395,396,397,398,399,400,401,402,403,404,405,406,407,408,409,410,411,412,413,414,415,416,417,418,419,420,421,422,423,424,425,426,427,428,429,430,431,437,438,439,440,441,442,443,444,445,446,447,448,449,450,451,452,453,454,455,456,457,458,459,460,461,462,463,464,465,466,467,468,469,470,471,472,473,474,475,476,477,478,479,480; frame align pad; reg k0xfff esi; order 184 6 < 4; reg _instr$1 ecx; reg _equal$1 ecx; reg _def$1 ecx; reg s5390 eax
bool __fastcall sub_101e8af0(tagFUNC *, Tuple *loop, int width, ISA_AVAILABILITY &isa, bool &nested)
{
    bool hasInstruction = false;
    bool hasComputation = false;
    if (!loop)
        return false;
    if (!$_tls_0.favorSpeed)
        FAIL(WHY_SIZE, 1404);

    TupleType elementType = g_103f38b8;
    tagBLOCK *end = InfoOf(loop)->exit->block;
    for (tagBLOCK *statement = InfoOf(loop)->body->block; statement != end; statement = NextStatement(statement)) {
        TupleType type = g_103f38b8;
        bool hasType = false;
        for (Tuple *t = statement->first->next; t != statement->last; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR) || t->opcode == 0x529)
                continue;
            if (t->kind == KIND_CALL)
                FAIL(WHY_CALL, 1200);
            if (t->kind == KIND_BRANCH)
                FAIL(WHY_BRANCH, 1100);
            if (t->opcode == 0x510 && !t->memory && IsSym(t->dst) && SymOf(t->dst)->def)
                FAIL(WHY_ASSIGNMENT, 1305);
            if (t->opcode == 0x514 && !VECT_IsAddressInstruction(t)
                    && !vectorOpcodeTable.exists(0x514, t->type, t->src->type, width, isa))
                FAIL(WHY_CONVERT, 1101);
            for (Tuple *src = t->src; src; src = src->next) {
                if (IsSym(src) && src->sym->def && src->sym->base->next && SymOf(src)->def->type.size != src->type.size)
                    FAIL(WHY_CONVERT, 1101);
            }

            if (VECT_IsMemoryOperation(t)) {
                if (t->opcode == 0x512 && IsSym(t->dst) && SymOf(t->dst)->def) {
                    int number = t->dst->sym->number;
                    CopyMap::iterator none = Copies()->end();
                    if ($_tls_0.copies->find(number) != none)
                        continue;
                }
                MemoryReference *memory = t->memory;
                if (!memory)
                    FAIL(WHY_UNTRACKED, 1200);
                if (InfoOf(loop)->field_b3)
                    FAIL(WHY_NO_DEPENDENCES, 1200);
                bool contiguous;
                if (!VECT_VectorizeMemoryAccess(t, loop, &contiguous))
                    FAIL(WHY_CONSTANT_MEMORY, 1203);
                if (!VECT_ContiguousMemoryAccess(t, loop)
                        && !(KindMask(t->type.base, 0x1e) && (t->type.size == 4 || t->type.size == 8))
                        && !(t->type == g_103f38c4) && !(t->type == g_103f38c8))
                    FAIL(WHY_MEMORY_WIDTH, 1202);
                Tuple *base = memory->base;
                if (KindOf(base) != 3 && !memory->field_33 && IsVariant(base, loop))
                    FAIL(WHY_VARIANT_BASE, 1201);
                if (sub_101a3ef0(t, loop, true))
                    FAIL(WHY_BACK_EDGE, 1200);
                if (sub_101a3ef0(t, loop, false))
                    nested = true;
                type = sub_10162250(t->type, type);
                hasInstruction = true;
                hasType = true;
                if (t->opcode == 0x510) {
                    Tuple *src = t->src;
                    if (src) {
                        DoLoop *current = InfoOf(loop);     // read again for every operand, as in the original
                        do {
                            if (IsInductionUse(src, loop, current)) {
                                hasComputation = true;
                                break;
                            }
                            src = src->next;
                            current = InfoOf(loop);
                        } while (src);
                    }
                }
                continue;
            }

            if (t->memory)
                continue;
            if (!KindMask(t->type.base, 0x1e) && t->type.base != 5)
                FAIL(WHY_INSTRUCTION, 1102);
            switch (t->opcode) {
            case 0x50d:
            case 0x517:
                continue;
            case 0x53d:
                FAIL(WHY_CONTROL_FLOW, 1100);
            case 0x510:
                type = sub_10162250(t->type, type);
                hasInstruction = true;
                hasType = true;
                break;
            case 0x514:
                if (!vectorOpcodeTable.exists(t->opcode, t->type, t->src->type, width, isa))
                    FAIL(WHY_CONVERT, 1101);
                type = sub_10162250(t->type, type);
                type = sub_10162250(t->src->type, type);
                hasInstruction = true;
                hasType = true;
                hasComputation = true;
                break;
            case 0x530:
            case 0x537: {
                if (!vectorOpcodeTable.exists(t->opcode, t->type, width, isa))
                    FAIL(WHY_SHIFT, 1103);
                Tuple *amount = t->src->next;
                unsigned char kind = amount->kind;
                bool invariant = kind == KIND_SYM && PrevOf(amount) && PrevOf(amount)->ssaBits & ~3
                    && SbvTestBit($_tls_0.invariants, SsaNumberOf(PrevOf(amount)))
                    && (KindOf(PrevOf(PrevOf(amount))) == KIND_ENTRY || PrevOf(PrevOf(amount))->statement->loop != loop);
                if (!KindMask(kind, 0x180) && !invariant)
                    FAIL(WHY_SHIFT_AMOUNT, 1103);
                type = sub_10162250(t->type, type);
                hasInstruction = true;
                hasType = true;
                hasComputation = true;
                break;
            }
            case 0x553:
                if (!vectorOpcodeTable.exists(VectorOpcodeTable::GetOpcode(IntrinsicOf(t)), t->type, width, isa))
                    FAIL(WHY_INTRINSIC, 1102);
                type = sub_10162250(t->type, type);
                hasInstruction = true;
                hasType = true;
                hasComputation = true;
                break;
            default:
                if (!vectorOpcodeTable.exists(t->opcode, t->type, width, isa))
                    FAIL(WHY_INTRINSIC, 1102);
                type = sub_10162250(t->type, type);
                hasInstruction = true;
                hasType = true;
                hasComputation = true;
                break;
            }
        }
        if (hasType) {
            if (elementType.bits == g_103f38b8.bits)
                elementType = type;
            else if (elementType.size != type.size)
                FAIL(WHY_SIZES, 1304);
        }
    }
    if (!hasComputation)
        FAIL(WHY_NO_COMPUTATION, 1300);
    if (!hasInstruction)
        FAIL(WHY_EMPTY, 1300);
    if (elementType.bits == g_103f38ac.bits || elementType.bits == g_103f38b0.bits || elementType.bits == g_103f38b4.bits
            || elementType.base == 0xc && elementType.size <= 16 || elementType.base == 0xd && elementType.size <= 16
            || elementType.base == 0xe && elementType.size <= 16)
        FAIL(WHY_VECTOR_TYPE, 1305);
    if (elementType.base == 6 || elementType.base == 7)
        FAIL(WHY_MULTIBYTE, 1305);
    loop->info->elementType = elementType;

    // Every operand of the instructions needs a vector form too.
    tagBV *reductions = BvAllocPbv(MEMPOOL_9);
    int pastReductions = 0;
    reductions->pool = MEMPOOL_9;
    end = InfoOf(loop)->exit->block;
    for (tagBLOCK *statement = InfoOf(loop)->body->block; statement != end; statement = NextStatement(statement)) {
        for (Tuple *t = statement->first->next; t != statement->last; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR) || VECT_IsAddressInstruction(t))
                continue;
            if (t->opcode == 0x529) {
                if (pastReductions)
                    continue;
                if (!sub_10176f40(t, loop, 0, 0, 0))
                    FAIL(WHY_REDUCTION, 1105);
                if (InfoOf(loop)->field_e4)
                    FAIL(WHY_TRIP_COUNT, 1303);
                SbvSetBit(reductions, t->dst->sym->number);
                continue;
            }
            if (VECT_IsMemoryOperation(t)) {
                unsigned long opcode = t->opcode == 0x510 ? 0x513 : 0x512;
                int memoryWidth = VECT_CgGetMemoryOperationWidth(t, InfoOf(loop)->elementType, width);
                if (!vectorOpcodeTable.exists(opcode, t->type, memoryWidth, isa))
                    FAIL(WHY_REDUCTION_OPCODE, 1105);
            }
            pastReductions = 1;
            int lists = 0;
            for (Tuple *leaf = t->dst;; leaf = leaf->next) {        // the results, then the operands
                if (!leaf) {
                    if (lists++)
                        break;
                    leaf = t->src;
                    if (!leaf)
                        break;
                }
                if (leaf->operandFlags & 0x80)
                    continue;
                if (KindMask(KindOf(leaf), 6) && leaf->sym->def)
                    continue;
                if (KindOf(leaf) == 6)
                    continue;
                if (KindMask(KindOf(leaf), 0x180) && vectorOpcodeTable.exists(0x56b, leaf->type, width, isa))
                    continue;
                if (KindOf(leaf) == KIND_SYM && SbvTestBit(reductions, leaf->sym->number))
                    continue;
                if (IsSource(t, leaf) && sub_101a3e20(leaf, loop, width, isa))
                    continue;
                Tuple *def = 0;
                if (t->dst == leaf)
                    def = leaf;
                else if (KindOf(leaf) == KIND_SYM)
                    def = leaf->prev;
                if (def && def->kind == KIND_SYM && IsInvariantDef(def))
                    continue;
                FAIL(WHY_SCALAR_EXPANSION, 1104);
            }
        }
    }
    if ($_tls_0.module->flags & 0x100000 && isa > ISA_SSE2)
        FAIL(WHY_SSE2_ONLY, 1401);
    return true;
}
