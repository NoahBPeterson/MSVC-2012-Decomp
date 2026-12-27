// build: ltcg /Ob1 /Zc:wchar_t-
// MscProcessIntrinsic (misc.obj): turns an intrinsic of the front end into what the back end can take: a call of the
// run-time library, a block copy, other operands, or the same tuple with typed arguments. Gives the tuple to go on from.
// Members without a public name are named after what this function does with them, or after their offset.
enum TyBaseType { TyUInt = 2, TyBlock = 6, TyMultiByte = 7 };
enum TyFEAlign { TyAlignDefault = 0 };
enum tagMEMPOOL { POOL_0 };

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size, 12..16: the base type
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size) { Init(base, size, TyAlignDefault); }
    __forceinline unsigned Base() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

// Reads a member through a reference, so that equal reads stay apart (docs/codegen.md, *Reading fields*).
#define REF_READ(type, name, field) \
    __forceinline type name() { type &value = field; __assume(&value != 0); return value; }

class Tuple;
struct tagSYMBOL;
struct tagRICHTYPE;
#pragma pack(push, 1)
struct tagSYM {
    TupleType type;                                 // 0x00
    tagSYMBOL *symbol;                              // 0x04
    unsigned char storage;                          // 0x08
    unsigned char field_9;
    unsigned char : 2;                              // 0x0a
    unsigned char flag_a_2 : 1;
    unsigned char : 5;
    unsigned char field_b;
    tagSYM *base;                                   // 0x0c
    char field_10[8];
    Tuple *definition;                              // 0x18

    REF_READ(tagSYMBOL *, Symbol, symbol)
    REF_READ(Tuple *, Definition, definition)
};
class BottomUpInformation {
public:
    bool get_ipIsNoThrow();
};
struct CallNode {
    char field_0[0x50];
    BottomUpInformation info;                       // 0x50
};
struct SymMetadata {
    char field_0[0x14];
    unsigned char kind;                             // 0x14

    __forceinline unsigned char Kind() { unsigned char value = kind; __assume(this != 0); return value; }
};
struct tagSYMBOL {
    char field_0[0x20];
    union {
        unsigned flags;                             // 0x20
        struct {
            unsigned : 11;
            unsigned noReturn : 1;
            unsigned : 20;
        };
    };
    char field_24[0xc];
    tagRICHTYPE *richType;                          // 0x30
    unsigned char kind;                             // 0x34
    char field_35[6];
    unsigned flags_3b;                              // 0x3b
    char field_3f[0x15];
    SymMetadata *metadata;                          // 0x54
    CallNode *node;                                 // 0x58

    __forceinline CallNode *Node() { CallNode *value = node; __assume(this != 0); return value; }
    __forceinline unsigned char Convention() { unsigned value = flags; return value & 0x1c; }

    // The bit in a local: a value, not a test of the member.
    __forceinline unsigned Flag(int bit) { unsigned value = (flags_3b >> bit) & 1; return value; }
};
#pragma pack(pop)

struct tagFUNC {
    tagSYMBOL *symbol;                              // 0x00
    char field_4[0xe0];
    unsigned : 23;                                  // 0xe4
    unsigned flag_e4_23 : 1;
    unsigned : 8;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                                    // 0x04
    unsigned long opcode;                           // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;
    char field_e[2];
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;                                    // 0x18
    int field_1c[2];
    union { tagSYM *sym; tagSYMBOL *symbol; };      // 0x24
    union { __int64 value; tagSYM *reg; };          // 0x28
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;
    tagSYMBOL *helper;                              // 0x3c: the function to call, chosen by the front end
    unsigned char field_40;
    unsigned char : 2;                              // 0x41
    unsigned char flag_41_2 : 1;
    unsigned char flag_41_3 : 1;
    unsigned char : 4;
    char field_42[6];
    unsigned short intrinNum;                       // 0x48

    REF_READ(Tuple *, Next, next)
    REF_READ(tagSYM *, Sym, sym)
    // The value in a local of its own: each use has its copy.
    __forceinline unsigned char Kind() { unsigned char value = kind; __assume(this != 0); return value; }
    __forceinline unsigned short IntrinNum() { unsigned short value = intrinNum; __assume(this != 0); return value; }

    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertListAfter(Tuple *where, Tuple *list);
    static void InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
    static Tuple *AppendSrc(Tuple *t, Tuple *src);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *with);
    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *with);
    static Tuple *UnlinkSrc(Tuple *t, Tuple *src);
    static Tuple *UnlinkDst(Tuple *t, Tuple *dst);
    static void RemoveSrc(Tuple *t, Tuple *src);
    static void RemoveDst(Tuple *t, Tuple *dst);
    static void Remove(Tuple *t, int);
    static void RemoveEx(Tuple *t);
    static void Unlink(Tuple *t);
    static void Free(Tuple *t);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *ReverseList(Tuple *list);
    static Tuple *ChangeToSym(Tuple *leaf);
    static Tuple *ChangeToCall(Tuple *t, unsigned long opcode, Tuple *callee, unsigned char convention);
    static Tuple *MakeBlock();
    static Tuple *MakeCodeAddr(unsigned long opcode, tagSYMBOL *symbol);
    static Tuple *MakeExcept(unsigned long opcode, TupleType type);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeSym(unsigned long opcode, TupleType type, tagSYM *sym);
    static Tuple *MakeIndir(unsigned long opcode, TupleType type, tagSYM *sym, long offset, Tuple *base, Tuple *index,
                            unsigned int symbolTag, unsigned char alignment);
    static Tuple *MakeTmpReg(TupleType type);
    static Tuple *MakeTmpVar(TupleType type);
    static Tuple *MakeCall(unsigned long opcode, TupleType type, Tuple *dst, Tuple *callee, unsigned char convention,
                           void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeMbUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src, Tuple *size,
                              void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src,
                               void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeTmpMbUnary(unsigned long opcode, TupleType type, Tuple *src, Tuple *size,
                                 void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *src1, Tuple *src2,
                                void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeTmpIntrinsic(unsigned long opcode, TupleType type, Tuple *src1, Tuple *src2, Tuple *src3,
                                   Tuple *src4, unsigned short number, void (*insert)(Tuple *, Tuple *), Tuple *where);
};

// Tuple::kind
enum { KIND_VAR = 1, KIND_ADDRESS = 3, KIND_CODE_ADDRESS = 4, KIND_INT = 7, KIND_PAS = 0xb };
enum { OP_ADDRESS = 0x4fc, OP_INDIR = 0x4fe, OP_CODE_ADDRESS = 0x505, OP_ARGUMENT = 0x50d, OP_ASSIGN = 0x510,
       OP_BLOCK_ARGUMENT = 0x524, OP_BLOCK_ASSIGN = 0x525, OP_SUB = 0x52d, OP_CALL = 0x545, OP_THROW = 0x584,
       OP_RETHROW = 0x585 };

// Bodies of callees that the whole-program link looks into. Unlink leaves ecx alone; nobody reads Remove's second
// argument and Init's third. They stand as in tuple/splice.cpp, tuple/list_edits.cpp and tupleType/init.cpp.
__declspec(noinline) void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}
__declspec(noinline) void TupleType::Init(TyBaseType base, unsigned short size, TyFEAlign)
{
    bits = (size & 0xfff) | ((base & 0x1f) << 12);
}
// Init's arguments are the same in every call below; a second caller keeps the link from folding them into Init. Not in
// the original.
TupleType AnyType(TyBaseType base, unsigned short size) { return TupleType(base, size); }

struct tagSYMTAB;
struct SymtabHolder {
    char field_0[0x18];
    tagSYMTAB *symtab;                              // 0x18
};
struct tagMOD {
    char field_0[0x398];
    unsigned char flag_398_0 : 1;                   // 0x398
};
struct ThreadState {
    char field_0[0x848];
    tagMOD *module;                                 // 0x848
    char field_84c[0xdc98 - 0x84c];
    TupleType pointerType;                          // 0xdc98
    char field_dc9c[0xdcc4 - 0xdc9c];
    tagFUNC *func;                                  // 0xdcc4
    SymtabHolder *field_dcc8;                       // 0xdcc8
    char field_dccc[0x123ec - 0xdccc];
    int field_123ec;                                // 0x123ec: the front end chose the helpers
    char field_123f0[0x12410 - 0x123f0];
    unsigned : 13;                                  // 0x12410
    unsigned flag_12410_13 : 1;
    unsigned : 18;
    ThreadState();

    REF_READ(tagFUNC *, Func, func)
};
// The thread's block, defined here so that this file's own link gives the state its real place, 8 bytes in.
struct ThreadBlock { char field_0[8]; char state[sizeof(ThreadState)]; };
__declspec(thread) ThreadBlock tls_0;
static __forceinline ThreadState &State() { return *(ThreadState *)tls_0.state; }
// Through a pointer that is not folded into the read.
static __forceinline int HelperChosen()
{
    ThreadState *state = &State();
    __assume(state != 0);
    return state->field_123ec;
}

template <class T, class Validate> class AccessControlled {
public:
    T value;
    __forceinline operator T() const { return value; }
};
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> WpaBUPass;
namespace TypeSystem { int DoTypeOptimizations(); }

extern TupleType g_103e8170;
extern TupleType g_103e816c;
extern TupleType g_103e8168;     // an int, nothing, and a pointer

void MscTypeIntrinArgs(Tuple *t);
Tuple *CgiIntrin(tagFUNC *func, Tuple *t);
Tuple *WvmRetypeSingleFloatAsDouble(Tuple *t);
Tuple *RdrAddCvts(Tuple **leaf, TupleType type, Tuple **where);
Tuple *MscCxxIntrin(tagFUNC *func, Tuple *t);
Tuple *MscOpcodeAddr(Tuple *base, int size, unsigned char alignment);
void MscUnlinkAndFreeArgs(Tuple *t);
Tuple *MscCxxGenChkHelper(tagFUNC *func, Tuple *object, Tuple *dst, int notNull, Tuple *where);
Tuple *MscCxxReplicateSrc(Tuple *t, Tuple *where);
Tuple *MscCxxGetSDMUSrc(Tuple *t, Tuple *where);
Tuple *MscCxxGenVirtBaseHelper(Tuple *object, Tuple *table, int entry, int tableOffset, unsigned char alignment,
                               Tuple *where);
void ECGAddThrowType(tagFUNC *func, tagRICHTYPE *type);
tagSYMBOL *libentry(const char *name, int, unsigned long flags);
void SymSetSyDef(tagSYM *sym, Tuple *definition);
void SymPromoteTmpvarInSymtab(tagSYM *sym, tagSYMTAB *symtab);
Tuple *SduRemoveNoEffect(Tuple *t, int);
void SduMoveTreeAfter(Tuple *where, Tuple *t);
__declspec(noreturn) void assert(const unsigned short *file, int line);

static __forceinline int Log2(unsigned value)
{
    int log = 0;
    while (value >>= 1)
        log++;
    return log;
}
// An alignment as the operands keep it: 1 for one byte, 2 for two, 3 for four.
static __forceinline unsigned char AlignmentCode(unsigned size) { return Log2(size) + 1; }
#define Min(a, b) ((a) < (b) ? (a) : (b))
#define Max(a, b) ((a) > (b) ? (a) : (b))

// The mask in a local, returned by value, keeps the full-width `and` of the original (docs/codegen.md).
static __forceinline int IsRegister(Tuple *leaf)
{
    int mask = (1 << leaf->Kind()) & 6;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline int IsConstant(Tuple *leaf)
{
    int mask = (1 << leaf->kind) & 0x180;
    return mask;
}

// The run-time function to call: the one that came with the tuple, or the library's own. The check stands behind the
// choice, which keeps the pointer to the thread's state unfolded; before it, other registers come out.
static __forceinline tagSYMBOL *ChooseHelper(Tuple *t, const char *name)
{
    ThreadState *state = &State();
    tagSYMBOL *helper = state->field_123ec ? t->helper : libentry(name, 0, 0);
    __assume(state != 0);
    return helper;
}

// In a local that is known to be set: the read stays a value of its own and comes before the call's other arguments.
static __forceinline Tuple *Dst(Tuple *t)
{
    Tuple *dst = t->dst;
    __assume(dst != 0);
    return dst;
}

// Moves the first operand of `t` to the end of the call's.
#define MOVE_SRC(call, t)                   \
    {                                       \
        Tuple *leaf = (t)->src;             \
        Tuple::UnlinkSrc(t, leaf);          \
        Tuple::AppendSrc(call, leaf);       \
    }

// @ 0x100b7520 forced 0,29,30,31,32,33,34,35,36,37,38,26,27,28,1,2,14,51,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,15,16,17,18,19,20,21,22,23~,3,4,39,40,41,42,11,12,13,24,25,5,6,7,8,9,10,67,68,69,124,125,126,127,65,66,104,105,106,107,108,109,110,116,117,118,119,120,121,152,133,135,136,137,138,154,139,140,141,142,143,155,145,147,148,149,150,151,162,130,131,123,56,57,70,59,60,61,62,63,103,290,64,52,53,54,55,100,101,134,146,144,99,158,159,160,163,164,165,153~,161~,43,44,45,46,47,48,49,50,87,88,89,90,91,92,93,94,95,96,97,98,111,112,113,128,129,114,115,172,122,132,173,156/181,182,183,184,185,186,187,171,157,188,189,166,167,168,169,170,190,191,192,193,194,102,195,196,197,198,199,200,201,202,203,204,205,206,207,208,209,210,211,212,213,214,215,216,217,218,219,220,221,222,223,224,225,226,58,227,228,229,230,231,232,233,234,235,236,237,174,238,239,240,241,242,175,243,244,245,247,246,248,249,251,250,252,253,176,254,255,256,257,258,177,259,260,178,261,262,263,264,179,265,266,267,268,269,270,271,180,272,274,273,275,276,277,278,279,280,281,282,283,284,285,286,287,288,289~; counts entry=4520000 fill v@1=1:20000,2:100000,3:20000,4:100000,5:20000,6:100000,7:20000,8:100000,9:20000,10:100000,11:20000,12:100000,13:20000,14:100000,15:20000,16:100000,17:20000,18:100000,19:20000,20:100000,21:20000,22:100000,23:20000,24:100000,25:20000,27:20000,28:100000,29:20000,30:100000,32:100000,34:100000,37:20000,38:100000,40:100000,42:100000,43:20000,44:100000,46:100000,49:20000,50:100000,51:20000,52:100000,56:100000,60:100000,61:20000,62:100000,66:100000,68:100000,70:100000,71:20000,73:20000,79:20000,80:100000,81:20000,82:100000,83:20000,84:100000,85:20000,86:100000,88:100000,90:100000,92:100000,94:100000,96:100000,98:100000,100:100000 @9=700 @10=0 @65=700 @66=300 @69=300 @70=700 @73=300 @74=700 @89=300 @90=700 @93=700 @94=300 @129=300 @130=700 @133=300 @134=700 @137=700 @138=0 @157=300 @158=700 @169=700 @170=300 @189=300 @190=700 @237=700 @238=0 @305=700 @306=300 @309=300 @310=700 @321=700 @322=300 @337=700 @338=300 @353=300 @354=700 @361=300 @362=700 @369=700 @370=300 @385=300 @386=700 @393=0 @394=700 @397=300 @398=700 @405=700 @406=0 @433=700 @434=300 @525=700 @526=0 @549=0 @550=700 @557=0 @558=700 @565=700 @566=0 @621=300 @622=700 @625=300 @626=700 @633=700 @634=300 @653=700 @654=0 @969=700 @970=300 @1033=300 @1034=700; frame align pad; speed off; conv ?MakeCodeAddr@Tuple@@SIPAV1@KPAUtagSYMBOL@@@Z align; conv ?MakeTmpIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@111GP6IX11@Z1@Z dead=0,5; conv ?ECGAddThrowType@@YIXPAUtagFUNC@@PAUtagRICHTYPE@@@Z dead=0; prio t4222 first; reg k0#9 esi; prio s5108 last; prio t4231 first; reg t4232 edx; reg t3992 ecx
Tuple *MscProcessIntrinsic(tagFUNC *func, Tuple *t)
{
    Tuple *result = t;
    unsigned char dstAlignment = 0;
    unsigned char srcAlignment = 0;
    Tuple *dst;

    switch (t->intrinNum) {
    case 0x17a:
    case 0x17c:
    case 0x17e:
    case 0x21a:
    case 0x21c:
    case 0x21d:
    case 0x21e:
    case 0x608:
    case 0x689:
    case 0x6b0:
        break;

    case 0x10:
    case 0x17:
    case 0x60:
    case 0x64:
    case 0x68:
    case 0x6a:
    case 0x6e:
    case 0x72:
    case 0x7e:
    case 0x80:
    case 0x82:
    case 0x84:
    case 0x150:
    case 0xe6:
    case 0xe7:
    case 0xe8:
        if (State().field_123ec && State().module->flag_398_0) {
            MscTypeIntrinArgs(t);
            result = WvmRetypeSingleFloatAsDouble(t);
            break;
        }
        // fall through
    default:
        MscTypeIntrinArgs(t);
        result = CgiIntrin(func, t);
        break;

    case 0xdc:
    case 0xdd:
    case 0x221:
    case 0xa56: case 0xa57: case 0xa58: case 0xa59: case 0xa5a: case 0xa5b:
    case 0xa62: case 0xa63: case 0xa64: case 0xa65: case 0xa66: case 0xa67:
    case 0xa6a: case 0xa6b: case 0xa6c: case 0xa6d: case 0xa6e: case 0xa6f:
    case 0xb84: case 0xb85: case 0xb86: case 0xb87: case 0xb88: case 0xb89:
        result = CgiIntrin(func, t);
        break;

    case 0xa8:
        MscTypeIntrinArgs(t);
        CgiIntrin(func, t);
        dst = t->dst;
        result = RdrAddCvts(&dst, g_103e8168, &t);
        break;

    case 0xac: {                                    // a block copy: of a small constant size it needs no call
        MscTypeIntrinArgs(t);
        Tuple *args = t->src;
        Tuple *size = args->next->next->sym->definition->src;
        if (IsConstant(size) && size->value != 0 && (unsigned __int64)size->value < 0x1000) {
            Tuple *dstAlign = args->Next()->Next()->Next();
            Tuple *srcAlign;
            if (dstAlign) {
                if (dstAlign->kind == KIND_PAS) {
                    dstAlign = 0;
                    srcAlign = 0;
                } else {
                    srcAlign = dstAlign->next;
                }
            } else {
                srcAlign = 0;
            }
            Tuple *address = Tuple::MakeTmpVar(State().pointerType);
            Tuple *definition = t->src->sym->definition;
            Tuple::MakeUnary(OP_ASSIGN, State().pointerType, address, definition->src, Tuple::InsertBefore, definition);
            Tuple::ReplaceSrc(definition, definition->src, address);
            Tuple::RemoveDst(t, t->dst);
            if (dstAlign && srcAlign) {
                Tuple *constant = dstAlign->sym->definition->src;
                if (constant->kind != KIND_INT)
                    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\misc.c", 0xab7);
                __int64 alignment = Max(constant->value, 1);
                dstAlignment = Min(AlignmentCode(alignment), AlignmentCode(8));
                constant = srcAlign->sym->definition->src;
                if (constant->kind != KIND_INT)
                    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\misc.c", 0xac1);
                alignment = Max(constant->value, 1);
                srcAlignment = Min(AlignmentCode(alignment), AlignmentCode(8));
            }
            dst = MscOpcodeAddr(definition, size->value, dstAlignment);
            Tuple *src = MscOpcodeAddr(t->src->next->sym->definition, size->value, srcAlignment);
            Tuple *copy = Tuple::MakeMbUnary(OP_BLOCK_ASSIGN, dst->type, dst, src, size, Tuple::InsertListAfter, t);
            MscUnlinkAndFreeArgs(t);
            Tuple::Remove(t, 1);
            result = Tuple::Copy(address, POOL_0);
            Tuple::InsertListAfter(copy, result, 0);
        } else {
            CgiIntrin(func, t);
        }
        break;
    }

    case 0xde: {                                    // the second argument becomes the variable's address
        Tuple *definition = t->src->next->sym->definition;
        Tuple *src = definition->src;
        if (src->kind == KIND_VAR && src->reg && src->sym->storage == 3 && src->sym->Definition()) {
            Tuple *load = src->sym->Definition();
            tagSYM *sym = load->src->sym;
            Tuple::ReplaceSrc(definition, src, Tuple::MakeSym(OP_ADDRESS, sym->type, sym));
            Tuple::Remove(load, 1);
        } else {
            tagSYM *sym = src->sym;
            Tuple::ReplaceSrc(definition, src, Tuple::MakeSym(OP_ADDRESS, sym->type, sym));
        }
        break;
    }

    case 0xdf:
        if (!State().field_123ec)
            CgiIntrin(func, t);
        break;

    case 0x151: {                                   // throw
        MscTypeIntrinArgs(t);
        dst = t->dst;
        Tuple *type = t->src;
        if (type->next->next)
            type = type->next;
        Tuple *src = type->sym->definition->src;
        if (src->kind == KIND_ADDRESS) {
            src->sym->base->flag_a_2 |= (State().Func() ? State().Func() : func)->flag_e4_23;
            if (WpaBUPass && TypeSystem::DoTypeOptimizations() && src->sym->base->Symbol()) {
                tagRICHTYPE *richType = src->sym->base->Symbol()->richType;
                if (richType)
                    ECGAddThrowType(func, richType);
            }
        }
        tagSYMBOL *thrower;                         // set by one of the two ways below
        if (t->src->next->next) {
            Tuple *definition = t->src->sym->definition;
            thrower = definition->src->symbol;
            Tuple::Unlink(definition);
            Tuple::Free(definition);
        }
        if (!HelperChosen())
            thrower = libentry("_CxxThrowException", 0, 0x80);
        if (thrower->noReturn ||
            (thrower->kind == 4 && thrower->Flag(15) && thrower->Node()->info.get_ipIsNoThrow()))
            thrower->noReturn = 0;
        Tuple *callee = Tuple::MakeCodeAddr(OP_CODE_ADDRESS, thrower);
        result = Tuple::MakeCall(OP_CALL, t->type, 0, callee, 0x10, Tuple::InsertBefore, t);
        if (t->src->next->next)
            result->src->next = t->src->next;
        else
            result->src->next = t->src;
        t->src = 0;
        Tuple::Unlink(t);
        Tuple::Free(t);
        break;
    }

    case 0x152: {
        Tuple *definition = t->src->sym->definition;
        Tuple *src = definition->src;
        result = Tuple::MakeExcept(OP_THROW, src->type);
        Tuple::AppendSrc(result, src);
        Tuple::InsertBefore(t, result);
        Tuple::Unlink(definition);
        Tuple::Free(definition);
        Tuple::Unlink(t);
        Tuple::Free(t);
        break;
    }

    case 0x223:
        result = Tuple::MakeExcept(OP_RETHROW, g_103e816c);
        Tuple::InsertBefore(t, result);
        Tuple::Unlink(t);
        Tuple::Free(t);
        break;

    case 0x17b: {
        Tuple *constant = t->src->next->next;
        if (constant)
            constant = constant->sym->definition->src;
        if (constant && (int)constant->value == 1)
            break;
        t->intrinNum = 0xba8;
        if (constant) {
            Tuple *leaf = t->src->next->next;
            Tuple::UnlinkSrc(t, leaf);
            SduRemoveNoEffect(leaf, 1);
        }
        break;
    }

    case 0x178:                                     // a call of a named function
    case 0x17d:
    case 0x224:
    case 0x225: {
        bool isFirst = t->IntrinNum() == 0x178 || t->IntrinNum() == 0x17d;
        Tuple *definition = t->src->sym->definition;
        tagSYMBOL *callee = definition->src->symbol;
        Tuple::RemoveSrc(t, t->src);
        Tuple::Remove(definition, 1);
        bool byMetadata = false;
        if (t->IntrinNum() == 0x17d || t->IntrinNum() == 0x224 || t->IntrinNum() == 0x225) {
            t->src = Tuple::ReverseList(t->src);
            Tuple *block = Tuple::MakeBlock();
            t->next = block;
            block->next = 0;
            Tuple *end = Tuple::MakeBlock();
            Tuple::InsertAfter(t, end);
            SduMoveTreeAfter(end, t);
            Tuple::Unlink(end);
            Tuple::Free(end);
            end = t->next;
            t->next = 0;
            end->prev = 0;
            Tuple::Free(end);
            if (t->IntrinNum() != 0x17d && callee->metadata->Kind() == 2)
                byMetadata = true;
        }
        if (t->IntrinNum() == 0x178) {
            Tuple *first = t->src;
            if (first && first->Next()) {
                Tuple *src = first->Sym()->Definition()->src;
                Tuple *second = first->Next()->sym->definition;
                if (second->src->Kind() == KIND_CODE_ADDRESS && second->src->symbol->metadata->Kind() == 2 &&
                    src->Kind() != KIND_INT) {
                    Tuple *delegate = second->dst;
                    TupleType type = src->type;
                    if (src->Kind() != 2 || (IsRegister(src) && src->sym->definition)) {
                        Tuple *where = first->Sym()->Definition();
                        Tuple *copy;
                        if ((type.bits & 0x1f000) == TyMultiByte << 12)
                            copy = Tuple::MakeTmpMbUnary(OP_BLOCK_ASSIGN, type, src, Tuple::MakeIntConst(g_103e8168, 0),
                                                         Tuple::InsertBefore, where);
                        else
                            copy = Tuple::MakeTmpUnary(OP_ASSIGN, type, src, Tuple::InsertBefore, where);
                        Tuple::ChangeToSym(copy->dst);
                        Tuple::ReplaceSrc(where, src, copy->dst);
                        src = copy->dst;
                        src->sym->definition = 0;
                    }
                    Tuple *argument;
                    if ((type.bits & 0x1f000) == TyMultiByte << 12)
                        argument = Tuple::MakeTmpMbUnary(OP_BLOCK_ARGUMENT, type, src, Tuple::MakeIntConst(g_103e8168, 0),
                                                         Tuple::InsertBefore, t);
                    else
                        argument = Tuple::MakeTmpUnary(OP_ARGUMENT, type, src, Tuple::InsertBefore, t);
                    Tuple *call = Tuple::MakeTmpIntrinsic(0x553, delegate->type, Dst(argument), delegate, 0, 0, 0xbaa,
                                                          Tuple::InsertBefore, t);
                    argument = Tuple::MakeTmpUnary(OP_ARGUMENT, call->type, call->dst, Tuple::InsertBefore, t);
                    Tuple::ReplaceSrc(t, t->src->next, argument->dst);
                }
            }
        }
        result = Tuple::ChangeToCall(t, OP_CALL, Tuple::MakeCodeAddr(OP_CODE_ADDRESS, callee), callee->Convention());
        if (isFirst) {
            result->flag_41_3 = 1;
            State().flag_12410_13 = 1;
        }
        result->flag_41_2 = byMetadata;
        break;
    }

    case 0x21b: {                                   // a block read through a pointer, into a variable of its own
        if (State().module->flag_398_0)
            break;
        if (!func->symbol->Flag(20))
            break;
        Tuple *definition = t->src->sym->definition;
        Tuple *definition2 = t->src->next->sym->definition;
        Tuple *src = definition->src;
        Tuple *copy;
        if (IsRegister(src) && src->Sym()->Definition() && (src->type.Base() == TyBlock || src->type.Base() == TyMultiByte)) {
            copy = src->Sym()->Definition();
        } else {
            if (src->type.Base() != TyBlock && src->type.Base() != TyMultiByte) {
                Tuple *address = Tuple::MakeTmpUnary(OP_ASSIGN, src->type, src, Tuple::InsertBefore, t);
                src = Tuple::MakeIndir(OP_INDIR, t->type, 0, 0, address->dst, 0, 0, 0xff);
            }
            Tuple *variable = Tuple::MakeTmpVar(t->type);
            SymPromoteTmpvarInSymtab(variable->sym, State().field_dcc8->symtab);
            copy = Tuple::MakeMbUnary(OP_BLOCK_ASSIGN, t->type, variable, src, Tuple::MakeIntConst(g_103e8168, t->type.Size()),
                                      Tuple::InsertBefore, t);
        }
        Tuple::Unlink(definition);
        Tuple::Free(definition);
        Tuple::Unlink(definition2);
        Tuple::Free(definition2);
        Tuple::Unlink(t);
        Tuple::Free(t);
        return copy;
    }

    case 0x736:
    case 0x737:
    case 0x738:
    case 0x739:
    case 0x73a:
    case 0x73b:
        result = MscCxxIntrin(func, t);
        break;

    case 0x73c:                                     // dynamic_cast: of a pointer, of a reference
    case 0x73d: {
        unsigned short number = t->intrinNum;
        int isReference = 0;
        Tuple *third = t->src->next->next->sym->definition;
        Tuple *first = t->src->sym->definition;
        if (number == 0x73d)
            isReference = 1;
        Tuple *reference = Tuple::MakeTmpUnary(OP_ARGUMENT, g_103e8168, Tuple::MakeIntConst(g_103e8168, isReference),
                                               Tuple::InsertBefore, third);
        Tuple *offset = Tuple::MakeTmpUnary(OP_ARGUMENT, g_103e8168, Tuple::MakeIntConst(g_103e8168, 0),
                                            Tuple::InsertBefore, first);
        Tuple *callee = Tuple::MakeCodeAddr(OP_CODE_ADDRESS, ChooseHelper(t, "__RTDynamicCast"));
        dst = t->dst;
        Tuple::UnlinkDst(t, dst);
        result = Tuple::MakeCall(OP_CALL, t->type, dst, callee, 0, Tuple::InsertBefore, t);
        if (IsRegister(dst) && dst->sym->definition)
            SymSetSyDef(dst->sym, result);
        MOVE_SRC(result, t);
        Tuple::AppendSrc(result, Dst(offset));
        MOVE_SRC(result, t);
        MOVE_SRC(result, t);
        Tuple::AppendSrc(result, reference->dst);
        Tuple::RemoveEx(t);
        break;
    }

    case 0x73e:                                     // the same, with the object behind a table of virtual bases
    case 0x73f: {
        unsigned short number = t->intrinNum;
        bool replicate = false;
        int isReference = 0;
        Tuple *definition = t->src->sym->definition;
        Tuple *object = definition->src;
        Tuple::UnlinkSrc(definition, object);
        Tuple *leaf = t->src;
        Tuple *source = leaf->Next()->sym->definition;
        leaf = leaf->Next();
        Tuple *target = leaf->Next()->sym->definition;
        leaf = leaf->Next();
        Tuple *offsetDefinition = leaf->Next()->sym->definition;
        int tableOffset = offsetDefinition->src->value;
        leaf = leaf->Next();
        Tuple *sizeDefinition = leaf->Next()->sym->definition;
        unsigned char alignment = AlignmentCode(sizeDefinition->src->value);
        leaf = leaf->Next();
        Tuple *entryDefinition = leaf->Next()->sym->definition;
        leaf = leaf->Next();
        int entry = entryDefinition->src->value;
        Tuple::UnlinkSrc(t, leaf);
        Tuple::Remove(entryDefinition, 1);
        Tuple::UnlinkSrc(t, t->src->next->next->next->next);
        Tuple::Remove(sizeDefinition, 1);
        Tuple::UnlinkSrc(t, t->src->next->next->next);
        Tuple::Remove(offsetDefinition, 1);
        Tuple::UnlinkSrc(t, t->src);
        Tuple::Remove(definition, 1);
        if (number == 0x73f)
            isReference = 1;

        Tuple *src = MscCxxGetSDMUSrc(object, t);
        if (!src) {
            src = object;
            replicate = true;
        }
        Tuple *second = Tuple::Copy(src, POOL_0);
        Tuple *third = Tuple::Copy(src, POOL_0);

        // The complete object of the pointer.
        Tuple *complete = Tuple::MakeTmpVar(g_103e8170);
        Tuple *label = MscCxxGenChkHelper(func, src, complete, 0, t);
        Tuple *table = replicate ? MscCxxReplicateSrc(src, label) : src;
        Tuple *base = replicate ? MscCxxReplicateSrc(src, label) : src;
        Tuple *address = MscCxxGenVirtBaseHelper(base, table, entry, tableOffset, alignment, label);
        Tuple::MakeUnary(OP_ASSIGN, complete->type, complete, address->dst, Tuple::InsertBefore, label);

        // Once more for the call's own argument.
        src = second;
        Tuple *argument = Tuple::MakeTmpVar(g_103e8170);
        label = MscCxxGenChkHelper(func, replicate ? MscCxxReplicateSrc(src, t) : src, argument, 0, t);
        table = replicate ? MscCxxReplicateSrc(src, label) : src;
        base = replicate ? MscCxxReplicateSrc(src, label) : src;
        address = MscCxxGenVirtBaseHelper(base, table, entry, tableOffset, alignment, label);
        Tuple::MakeUnary(OP_ASSIGN, argument->type, argument, address->dst, Tuple::InsertBefore, label);

        // How far the pointer is from it.
        src = third;
        RdrAddCvts(&complete, TupleType(TyUInt, 8), &t->prev);
        base = replicate ? MscCxxReplicateSrc(src, t) : src;
        RdrAddCvts(&base, TupleType(TyUInt, 8), &t->prev);
        Tuple *difference = Tuple::MakeTmpBinary(OP_SUB, base->type, complete, base, Tuple::InsertBefore, t);

        Tuple::Unlink(target);
        Tuple::InsertBefore(t, target);
        Tuple::Unlink(source);
        Tuple::InsertBefore(t, source);
        Tuple *reference = Tuple::MakeTmpUnary(OP_ARGUMENT, g_103e8168, Tuple::MakeIntConst(g_103e8168, isReference),
                                               Tuple::InsertBefore, target);
        src = Tuple::Copy(difference->dst, POOL_0);
        RdrAddCvts(&src, g_103e8168, &t->prev);
        Tuple *offset = Tuple::MakeTmpUnary(OP_ARGUMENT, g_103e8168, src, Tuple::InsertBefore, t);
        Tuple *pointer = Tuple::MakeTmpUnary(OP_ARGUMENT, g_103e8170, argument, Tuple::InsertBefore, t);

        Tuple *callee = Tuple::MakeCodeAddr(OP_CODE_ADDRESS, ChooseHelper(t, "__RTDynamicCast"));
        dst = t->dst;
        Tuple::UnlinkDst(t, dst);
        result = Tuple::MakeCall(OP_CALL, t->type, dst, callee, 0, Tuple::InsertBefore, t);
        if (IsRegister(dst) && dst->sym->definition)
            SymSetSyDef(dst->sym, result);
        Tuple::AppendSrc(result, Dst(pointer));
        Tuple::AppendSrc(result, Dst(offset));
        MOVE_SRC(result, t);
        MOVE_SRC(result, t);
        Tuple::AppendSrc(result, reference->dst);
        Tuple::RemoveEx(t);
        break;
    }

    case 0x740:                                     // dynamic_cast<void *>
        result = Tuple::ChangeToCall(t, OP_CALL, Tuple::MakeCodeAddr(OP_CODE_ADDRESS, ChooseHelper(t, "__RTCastToVoid")),
                                     0);
        break;

    case 0x741: {                                   // the same, with the object behind a table of virtual bases
        bool replicate = false;
        Tuple *definition = t->src->sym->definition;
        Tuple *object = definition->src;
        Tuple::UnlinkSrc(definition, object);
        Tuple *leaf = t->src;
        Tuple *offsetDefinition = leaf->Next()->sym->definition;
        int tableOffset = offsetDefinition->src->value;
        leaf = leaf->Next();
        Tuple *sizeDefinition = leaf->Next()->sym->definition;
        unsigned char alignment = AlignmentCode(sizeDefinition->src->value);
        leaf = leaf->Next();
        Tuple *entryDefinition = leaf->Next()->sym->definition;
        leaf = leaf->Next();
        int entry = entryDefinition->src->value;
        Tuple::UnlinkSrc(t, leaf);
        Tuple::Remove(entryDefinition, 1);
        Tuple::UnlinkSrc(t, t->src->next->next);
        Tuple::Remove(sizeDefinition, 1);
        Tuple::UnlinkSrc(t, t->src->next);
        Tuple::Remove(offsetDefinition, 1);
        Tuple::UnlinkSrc(t, t->src);
        Tuple::Remove(definition, 1);

        Tuple *src = MscCxxGetSDMUSrc(object, t);
        if (!src) {
            src = object;
            replicate = true;
        }
        Tuple *complete = Tuple::MakeTmpVar(g_103e8170);
        Tuple *label = MscCxxGenChkHelper(func, src, complete, 0, t);
        Tuple *table = replicate ? MscCxxReplicateSrc(src, label) : src;
        Tuple *base = replicate ? MscCxxReplicateSrc(src, label) : src;
        Tuple *address = MscCxxGenVirtBaseHelper(base, table, entry, tableOffset, alignment, label);
        Tuple::MakeUnary(OP_ASSIGN, complete->type, complete, address->dst, Tuple::InsertBefore, label);
        Tuple *argument = Tuple::MakeTmpUnary(OP_ARGUMENT, g_103e8170, complete, Tuple::InsertBefore, t);
        result = Tuple::ChangeToCall(t, OP_CALL, Tuple::MakeCodeAddr(OP_CODE_ADDRESS, ChooseHelper(t, "__RTCastToVoid")),
                                     0);
        Tuple::AppendSrc(result, argument->dst);
        break;
    }

    case 0x74f:
    case 0x756:
        Tuple::ReplaceDst(t, t->dst, Tuple::MakeTmpVar(t->dst->type));
        break;

    case 0x750: case 0x751: case 0x752: case 0x753: case 0x754: case 0x755:
    case 0x84b: case 0x84c: case 0x84d: case 0x84e: case 0x84f: case 0x850:
    case 0x851: case 0x852: case 0x853: case 0x854: case 0x855: case 0x856: {
        Tuple *definition = t->src->sym->definition;
        Tuple *src = definition->src;
        TupleType type = t->dst->type;
        Tuple *reg = Tuple::MakeTmpReg(type);
        result = Tuple::MakeUnary(0x514, type, reg, src, Tuple::InsertBefore, t);
        reg->sym->definition = result;
        Tuple::Unlink(definition);
        Tuple::Free(definition);
        Tuple::Unlink(t);
        Tuple::Free(t);
        break;
    }
    }
    return result;
}
