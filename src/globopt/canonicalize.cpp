// The walk over a whole function that puts instructions into the form global optimisation expects: memory operands get
// their displacement folded into an address register, float divisions become multiplications, integer remainders by a
// constant become divide, multiply and subtract, and each temporary's defining and using blocks are recorded
// (globopt.obj).
// build: ltcg /O2

#include "accessors.h"
struct tagSYMBOL;
struct tagHASHENTRY;
struct tagGOPTLIST;
struct tagBV;
struct s_realt;
class Tuple;

enum tagMEMPOOL { POOL_0 };
enum FPMOperation { FPM_0 };

class TupleType {
public:
    unsigned bits;                              // bits 12..16: the base type
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

class Tuple {
public:
    void *vtable;                               // 0x00
    Tuple *next;                                // 0x04
    int opcode;                                 // 0x08
    unsigned char kind;                         // 0x0c
    unsigned char flags;                        // 0x0d  1: instruction
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                             // 0x10
    int field_14;
    Tuple *prev;                                // 0x18
    unsigned operandFlags;                      // 0x1c
    unsigned short line;                        // 0x20
    unsigned short field_22;
    union {                                     // 0x24
        struct tagSYM *sym;
        struct { unsigned char field_24; unsigned char cseState; };
    };
    struct tagBLOCKINFO *blockInfo;             // 0x28  of a block start
    int field_2c;
    Tuple *src;                                 // 0x30
    Tuple *dst;                                 // 0x34
    int field_38;                               // 0x38  displacement of a memory operand; bit 0 of a byte elsewhere
    Tuple *inlineList;                          // 0x3c
    int field_40;
    int field_44;
    unsigned short intrinNum;                   // 0x48

    unsigned char get_kind();
    void set_isGcPtrRef(unsigned char v);

    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static int __fastcall HasVolatile(Tuple *t);
    static int __fastcall HasVolatileSrc(Tuple *t);
    static int __fastcall HasVolatileDst(Tuple *t);
    static tagSYMBOL *__fastcall GetCallFeSym(Tuple *t);
    static int __fastcall CallReferenceTooBigPasIndex(Tuple *t);
    static int __fastcall QueryCallSideEffect(Tuple *t);
    static unsigned char __fastcall QuerySideEffectDst(Tuple *t);
    static unsigned char __fastcall QuerySideEffectHelper(Tuple *t, unsigned char how);
    static Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
    static Tuple *__fastcall GetListTail(Tuple *t);
    static void __fastcall FreeList(Tuple *t);
    static void __fastcall Free(Tuple *t);
    static void __fastcall Remove(Tuple *t, int how);
    static void __fastcall SetKind(Tuple *t, unsigned char kind);
    static void __fastcall MoveBefore(Tuple *where, Tuple *t);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *__fastcall Volatilize(Tuple *t, int how);
    static Tuple *__fastcall UnlinkSrc(Tuple *t, Tuple *src);
    static Tuple *__fastcall AppendSrc(Tuple *t, Tuple *src);
    static void __fastcall AppendSrcMemRefRegs(Tuple *t, Tuple *src);
    static Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *__fastcall ReplaceDst(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *__fastcall ReplaceAndUnlinkSrc(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *__fastcall ReplaceSrcMemOpt(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *__fastcall MakeTmpReg(TupleType type);
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static Tuple *__fastcall MakeFloatConst(TupleType type, s_realt *value);
    static Tuple *__fastcall MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                                       void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src,
                                          void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                           void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
};

// A symbol that an instruction's operands name.
struct tagSYMINFO {                             // what tagSYM::info points to
    unsigned char field_0[0x10];
    int field_10;
    unsigned char field_14[0x20];
    tagSYMINFO *nextTouched;                    // 0x34  the symbols this walk has listed something for
    unsigned char field_38[0x18];
    tagGOPTLIST *copies;                        // 0x50
    unsigned char field_54[8];
    tagGOPTLIST *defs;                          // 0x5c
    tagGOPTLIST *uses;                          // 0x60
};

struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;                          // 0x04
    unsigned char symKind;                      // 0x08
    unsigned char field_9;
    unsigned char flagsA;                       // 0x0a
    unsigned char flagsB;                       // 0x0b  4: used in more than one block
    tagSYMINFO *info;                           // 0x0c
    unsigned char field_10[8];
    Tuple *def;                                 // 0x18
    tagHASHENTRY *hash;                         // 0x1c
    unsigned char field_20[4];
    int size;                                   // 0x24
    int offset;                                 // 0x28  in the storage that `info` stands for
    unsigned char field_2c[0x10];
    struct tagBLOCKINFO *defBlock;              // 0x3c
    struct tagBLOCKINFO *useBlock;              // 0x40
    unsigned char field_44[0x20];
};

struct tagREGIONLINK {
    unsigned char field_0[8];
    tagREGIONLINK *next;                        // 0x08
    unsigned char field_c[0x40];
    unsigned flags;                             // 0x4c
};

struct tagBLOCKINFO {
    unsigned char field_0[0xac];
    tagREGIONLINK *regions;
};

class BottomUpInformation {
public:
    bool get_ipIsNoReturn();
    bool get_ipRecursive();
    bool get_ipHasOnlyCanCseIntrinsics();
};

struct tagFUNCSYMINFO {
    unsigned char field_0[0x50];
    BottomUpInformation bottomUp;
};

#pragma pack(push, 1)
struct tagSYMBOL {
    unsigned char field_0[0x20];
    unsigned flags;                             // 0x20
    unsigned char field_24[0x10];
    unsigned char symbolClass;                  // 0x34  4: a function
    unsigned char field_35[6];
    unsigned field_3b_0 : 15;                   // 0x3b
    unsigned hasInfo : 1;
    unsigned char field_3f[0x19];
    tagFUNCSYMINFO *funcInfo;                   // 0x58
};

#pragma pack(push, 4)
struct tagCONSTTUPLE {                          // a constant operand
    unsigned char field_0[0x24];
    unsigned char real[4];                      // 0x24  a float constant starts here
    __int64 value;                              // 0x28
};
#pragma pack(pop)
#pragma pack(pop)

struct tagBLOCK {
    unsigned char field_0[0x1c];
    Tuple *first;                               // 0x1c
    Tuple *last;                                // 0x20
};

struct tagFLOWGRAPH {
    tagBLOCK *head;
    tagBLOCK *tail;
};

struct tagFUNC {
    tagSYMBOL *symbol;                          // 0x00
    int field_4;
    tagFLOWGRAPH *graph;                        // 0x08
    unsigned char field_c[0x3c];
    int lineBase;                               // 0x48
    unsigned char field_4c[0x98];
    unsigned flags;                             // 0xe4
};

struct tagSYMCHUNK {
    tagSYMCHUNK *next;
    tagSYM *end;
    int field_8;
    tagSYM symbols[1];
};

struct tagSYMPOOL {
    unsigned char field_0[0x10];
    tagSYMCHUNK *chunks;
};

struct tagBV {
    void *field_0;
    int pool : 8;
    unsigned size : 24;
};

struct tagINTR_INFO {
    unsigned __int64 flags;
    unsigned char field_8[0x10];
};

// The compiler's state, one block for each thread.
struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
};

struct ThreadState {
    unsigned char field_8[0x7ac - 0x8];
    Tuple *freeRegTuples;                       // 0x7ac
    unsigned char field_7b0[0xdcb0 - 0x7b0];
    int currentLine;                            // 0xdcb0
    unsigned char field_dcb4[0xdcbc - 0xdcb4];
    int currentTupleLine;                       // 0xdcbc
    unsigned char field_dcc0[0xdccc - 0xdcc0];
    tagFUNC *function;                          // 0xdccc
    unsigned char field_dcd0[0xdd00 - 0xdcd0];
    int field_dd00;                             // 0xdd00
    unsigned char field_dd04[0xde34 - 0xdd04];
    tagSYMINFO *touchedSyms;                    // 0xde34
    unsigned char field_de38[0xde7c - 0xde38];
    tagBV *initializerRefs;                     // 0xde7c
    unsigned char field_de80[0xf5b4 - 0xde80];
    unsigned char field_f5b4;                   // 0xf5b4
    unsigned char field_f5b5[3];
    unsigned char field_f5b8[0x1073c - 0xf5b8];
    int field_1073c;                            // 0x1073c
    unsigned char field_10740[0x11534 - 0x10740];
    tagSYMPOOL *symbols;                        // 0x11534
    unsigned char field_11538[0x123f4 - 0x11538];
    int field_123f4;                            // 0x123f4
};
struct ThreadBlock {
    int field_0[2];
    ThreadState state;                          // 0x08
};

// A register operand as the free list hands it out.
struct TupleBase {
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char allocationFlags;
    unsigned char condition;
    TupleType type;
    int field_14[4];
};

class RegTuple : public TupleBase {
    virtual int virtual_function_to_aid_debuggability();
public:
    tagSYM *sym;                                // 0x24
    tagSYM *reg;                                // 0x28
    __forceinline RegTuple() {}
};

extern "C" void *__cdecl memset(void *, int, unsigned);
__forceinline void *__cdecl operator new(unsigned, void *p) { return p; }
extern "C" int __cdecl _FMcompare(unsigned short mask, const s_realt *a, const s_realt *b);
void __cdecl warning(unsigned level, int number, ...);

char *__fastcall getmem(unsigned pool, unsigned size);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
unsigned long __fastcall MapOpcode(unsigned long opcode);
// The bodies of a few small callees: the compiler then knows which registers and which memory they leave alone, as it does
// when it sees the whole program.
__declspec(noinline) __int64 __fastcall our_abs64(__int64 value)
{
    if (value >= 0)
        return value;
    return -value;
}

unsigned short *__fastcall und_namew(tagSYMBOL *sym, int how);
tagSYM *__fastcall SymMakeTmpReg(TupleType type);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *def);
int __fastcall MscInitializerOptsAreAllowed(tagFUNC *func);
// The bodies of two callees: the compiler then leaves out the argument that Remove does not read, and passes the first two
// arguments of _FMcompare in registers.
__declspec(noinline) void __fastcall Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Tuple::Free(t);
}

struct s_realt {
    double value;
};

extern "C" __declspec(noinline) int __cdecl _FMcompare(unsigned short mask, const s_realt *a, const s_realt *b)
{
    double left = a->value, right = b->value;
    unsigned short relation = left == right ? 1 : left > right ? 2 : 4;
    return (mask & relation) != 0;
}

// A second caller of _FMcompare: with one alone the link would fix the constant arguments in the callee.
int __fastcall FloatConstantsAreEqual(tagCONSTTUPLE *a, tagCONSTTUPLE *b)
{
    return _FMcompare(1, (const s_realt *)a->real, (const s_realt *)b->real) &&
           _FMcompare(3, (const s_realt *)b->real, (const s_realt *)a->real);
}

void __fastcall GoptListInit();
tagGOPTLIST *__fastcall GoptListPush(tagGOPTLIST *list, void *item);
void __fastcall GoptTrackInitializerReferenced(tagFUNC *func, Tuple *t);
void __fastcall GoptCheckTooCheapCse(Tuple *t);
void __fastcall GoptCanonMbAssign(Tuple *t);
void __fastcall GoptRewriteDeadPopState(Tuple *t);
unsigned char __fastcall GoptIsExpressionRootCallInstruction(Tuple *t);
unsigned char __fastcall GoptWvmCanCopyProp(Tuple *t, Tuple *def);
unsigned char __fastcall GoptCheckAssumeNoevalExpr(Tuple *t, int *data);
unsigned char __fastcall GoptMarkNodesDontUse4CSE(Tuple *t, int *data);
unsigned char __fastcall FPMOperationIsAllowed(FPMOperation operation);
unsigned char __fastcall FPMIsPowTwo(Tuple *t);
unsigned char __fastcall GCAddIsInteriorPointer(Tuple *t);
unsigned char __fastcall GCHashEntryIsInteriorPointer(tagHASHENTRY *entry);

__declspec(noinline) unsigned char Tuple::get_kind()
{
    return kind;
}

__declspec(noinline) void Tuple::set_isGcPtrRef(unsigned char value)
{
    flags = (flags & 0x7f) | (value << 7);
}

// A second caller of set_isGcPtrRef: with one alone the link would fix the constant argument in the callee.
void __fastcall TupleCopyIsGcPtrRef(Tuple *to, Tuple *from)
{
    to->set_isGcPtrRef(from->flags >> 7);
}

int __fastcall SduWalkTree(Tuple *tree, unsigned char (__fastcall *visit)(Tuple *, int *));
void __fastcall SduMoveTreeBefore(Tuple *where, Tuple *tree);
Tuple *__fastcall SduRemoveNoEffect(Tuple *t, int how);
void __fastcall LoptAppendBlockMoveInitType(Tuple *t, TupleType type, unsigned char how);
int __fastcall MsIntConsiderDiv(Tuple *t);

extern const tagINTR_INFO Intrin_attrs[];
extern s_realt Flone;
extern TupleType g_103e7920;
extern TupleType g_103e7924;
__declspec(thread) ThreadBlock tls_0;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

CHECKED_READ(src)
CHECKED_READ(dst)
CHECKED_READ(next)
CHECKED_READ(hash)
CHECKED_READ(line)
CHECKED_READ(funcInfo)
CHECKED_READ(kind)
CHECKED_READ(sym)
CHECKED_READ(operandFlags)
CHECKED_READ(cseState)
CHECKED_READ(intrinNum)

static __forceinline bool HasIntrinsicAttr(const Tuple *t, unsigned __int64 mask)
{
    return (Intrin_attrs[Read_intrinNum(t)].flags & mask) != 0;
}

// Is the operand a register or symbol (kind 1 or 2)?
static __forceinline int IsReg(const Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 6;
    __assume((unsigned)mask <= 6);
    return mask;
}

// Is the operand a memory reference (kind 5 or 6)?
static __forceinline int IsMemory(const Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 0x60;
    __assume((unsigned)mask <= 0x60);
    return mask;
}

static __forceinline int IsConstant(const Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 0x180;
    __assume((unsigned)mask <= 0x180);
    return mask;
}

static __forceinline int IsLeaf(const Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 0x7e;
    __assume((unsigned)mask <= 0x7e);
    return mask;
}

// Is the operand a register of the pass's own (symbol kind 3)?
#define IS_TEMP_REG(t) (IsReg(t) && Read_sym(t)->symKind == 3)

// Is the operand a register with a single definition?
#define HAS_DEF(t) (IsReg(t) && Read_sym(t)->def)

static __forceinline bool IsVolatileOperand(Tuple *t)
{
    int leaf = (1 << Read_kind(t)) & 0x7e;
    if (leaf) {
        if (t->operandFlags & 0x100)
            return true;
    } else if (t->flags & 1) {
        if (Tuple::HasVolatileSrc(t) || Tuple::HasVolatileDst(t))
            return true;
    }
    return false;
}

// Make this definition the one of the operand's symbol.
#define SET_SYM_DEF(operand, definition)               \
    if ((operand)->sym->info->field_10)                \
        SymSetSyDef((operand)->sym, definition);       \
    else                                               \
        (operand)->sym->def = definition

// Is it one of the integer base types (1 to 4)?
static __forceinline int IsIntegerType(TupleType type)
{
    int mask = (1 << type.BaseType()) & 0x1e;
    __assume((unsigned)mask <= 0x1e);
    return mask;
}

static __forceinline unsigned HasInfo(const tagSYMBOL *symbol)
{
    unsigned value = symbol->hasInfo;
    __assume(value <= 1);
    return value;
}

// The bits a constant shares with the number below it: none for a power of two.
static __forceinline __int64 LowerBits(const tagCONSTTUPLE *c)
{
    __int64 a = c->value;
    __int64 b = c->value;
    return (our_abs64(a) - 1) & our_abs64(b);
}

// Put the symbol on the list of those with something recorded, once.
#define TOUCH(info)                                         \
    if (!(info)->nextTouched) {                             \
        (info)->nextTouched = tls_0.state.touchedSyms;      \
        tls_0.state.touchedSyms = info;                     \
    }

// Move a memory operand's displacement into a register of its own.
static __forceinline void FoldDisplacement(Tuple *t, Tuple *mem)
{
    Tuple *value = Tuple::MakeIntConst(g_103e7920, mem->field_38);
    Tuple *load = Tuple::MakeTmpUnary(0x512, g_103e7920, value, Tuple::InsertBefore, t);
    mem->opcode = MapOpcode(0x4fe);
    if (t->cseState == 0x12)
        load->cseState = 0x12;
    mem->field_38 = 0;
    mem->src = Tuple::Copy(load->dst, POOL_0);
    mem->src->operandFlags |= 0x80;
    mem->src->operandFlags |= 0x40;
    Tuple::AppendSrcMemRefRegs(t, mem);
}

#define HAS_HASH(t) (IsReg(t) && (t)->sym->hash)

struct tagHASHENTRY {
    int field_0;
    int opcode;                                 // 0x04
    int field_8;
    Tuple *src;                                 // 0x0c
};

__declspec(noinline) unsigned char __fastcall GCHashEntryIsInteriorPointer(tagHASHENTRY *entry)
{
    if (entry->opcode != 0x52c)
        return 0;
    Tuple *a = entry->src;
    Tuple *b = a->next;
    if (((1 << a->kind) & 6) && (a->sym->flagsA & 0x40))
        return 1;
    if (((1 << b->kind) & 6) && (b->sym->flagsA & 0x40))
        return 1;
    if (((1 << a->kind) & 6) && Read_hash(a->sym) && GCHashEntryIsInteriorPointer(a->sym->hash))
        return 1;
    if (((1 << b->kind) & 6) && Read_hash(b->sym) && GCHashEntryIsInteriorPointer(b->sym->hash))
        return 1;
    return 0;
}

// Is `t` an addition with an operand that points into an object? The original reads most operands again for each test and
// keeps a few. Which reads go through an accessor here follows that: with the same spelling throughout, 7 to 13 of the 379
// blocks of GoptCanonicalize come out differently.
__forceinline unsigned char __fastcall GCAddIsInteriorPointer(Tuple *t)
{
    if (t->opcode != 0x52c)
        return 0;
    Tuple *left = t->src;
    if (IsReg(Read_src(t)) && (Read_sym(Read_src(t))->flagsA & 0x40))
        return 1;
    if (IsReg(left->next) && (Read_sym(Read_next(left))->flagsA & 0x40))
        return 1;
    if (IsReg(t->src) && Read_sym(Read_src(t))->def) {
        if ((Read_sym(Read_src(t))->def->flags & 0x80) || GCAddIsInteriorPointer(left->sym->def))
            return 1;
    } else if (IsReg(t->src) && Read_sym(t->src)->hash) {
        return GCHashEntryIsInteriorPointer(Read_sym(Read_src(t))->hash);
    }
    if (IsReg(t->src->next) && Read_sym(t->src->next)->def) {
        if ((Read_sym(Read_next(Read_src(t)))->def->flags & 0x80) || GCAddIsInteriorPointer(t->src->next->sym->def))
            return 1;
    } else if (IsReg(t->src->next) && Read_next(t->src)->sym->hash) {
        return GCHashEntryIsInteriorPointer(Read_sym(Read_next(Read_src(t)))->hash);
    }
    return 0;
}

CHECKED_READ(bits)

// GoptCheckTooCheapCse (cheapcse.cpp), inlined.
static __forceinline void CheckTooCheapCse(Tuple *t)
{
    unsigned opcode = t->opcode;
    if (opcode == 0x510 || t->cseState == 0x12)
        return;
    if (opcode == 0x517) {
        t->cseState = 3;
        return;
    }
    if (opcode == 0x514) {
        if ((Read_bits(&t->type) & 0x1f000) == 0x5000) {
            Tuple *src = t->src;
            if ((src->type.bits & 0x1f000) == 0x5000 &&
                t->type.Size() >= Read_src(t)->type.Size()) {
                Tuple *dst = t->dst;
                t->cseState = 3;
                if (HAS_DEF(dst)) {
                    Tuple *use;
                    Tuple *u = Tuple::FindUse(t, &use);
                    if (u && u->opcode == 0x50d) {
                        u = Tuple::FindUse(u, &use);
                        if (u->opcode == 0x545)
                            t->cseState = 0;
                    }
                }
            }
        }
        if (tls_0.state.field_123f4) {
            if (IsIntegerType(t->type) && t->type.Size() == 4) {
                Tuple *src = t->src;
                if (IsIntegerType(src->type) && src->type.Size() < 4)
                    t->cseState = 3;
            }
            return;
        }
        Tuple *src = t->src;
        if (Read_kind(src) == 2 && Read_sym(src)->symbol && (src->sym->symbol->flags & 0x1000000))
            t->cseState = 3;
        return;
    }
    if (GCAddIsInteriorPointer(t)) {
        t->cseState = 3;
        return;
    }
    if (opcode == 0x51c)
        t->src->sym->def->cseState = 3;
}

// Can the whole tree that computes this memory operand be found through the definitions?
static __forceinline bool IsDefinedMemory(const Tuple *t)
{
    return t->kind == 6 && (!t->src || HAS_DEF(t->src)) && (!t->dst || HAS_DEF(t->dst));
}

// Does something in the tree that computes this condition have to stay?
static __forceinline bool HasEffect(Tuple *condition)
{
    tagSYM *sym;
    if (HAS_DEF(condition))
        sym = condition->sym;
    else if (IsDefinedMemory(condition))
        sym = condition->src->sym;
    else
        return false;
    return !SduWalkTree(sym->def, GoptCheckAssumeNoevalExpr);
}

// Do two symbols name the same storage, in whole or in part?
static __forceinline bool Overlaps(const tagSYM *a, const tagSYM *b)
{
    return a == b || (a->info == b->info && a->offset < b->offset + b->size && b->offset < a->offset + a->size);
}

// The next instruction that uses what `t` defines; `*out` is the operand that names it. The compiler has to see that `out`
// is not kept anywhere.
__declspec(noinline) Tuple *__fastcall Tuple::FindUse(Tuple *t, Tuple **out)
{
    tagSYM *sym = t->dst->sym;
    for (Tuple *use = t->next; use; use = use->next) {
        if (use->flags & 1) {
            Tuple *s = use->src;
            while (s && !(IsReg(s) && Overlaps(s->sym, sym)))
                s = s->next;
            if (s) {
                if (out)
                    *out = s;
                return use;
            }
        } else if (((1 << use->kind) & 0xffe) && IsReg(use) && Overlaps(use->sym, sym)) {
            if (out)
                *out = use;
            break;
        }
    }
    return 0;
}

// @ 0x10110030 forced lines docs/forced/10110030.txt
void __fastcall GoptCanonicalize(tagFUNC *func, unsigned char optimize)
{
    tagBLOCKINFO *block = 0;
    unsigned char initializers = MscInitializerOptsAreAllowed(func);
    if (initializers) {
        tagBV *bv = BvAllocPbv((tagMEMPOOL)12);
        bv->pool = 12;
        ThreadState *state = &tls_0.state;
        __assume(state != 0);
        state->initializerRefs = bv;
    }
    GoptListInit();

    Tuple *end = func->graph->tail->last;
    Tuple *next;
    for (Tuple *t = func->graph->head->first->next; t != end; t = next) {
        next = t->next;
        if (t->kind == 0x19) {
            block = t->blockInfo;
        }
        if (!(t->flags & 1) || t->opcode == 0x512)
            continue;

        if (t->kind == 0x12 && (HasIntrinsicAttr(t, 0x200200000) || HasIntrinsicAttr(t, 0x2000000))) {
            for (tagREGIONLINK *r = block->regions; r; r = r->next)
                r->flags |= 0x10;
        }

        tls_0.state.currentTupleLine = Read_line(t);
        if (Read_line(t))
            tls_0.state.currentLine = t->line + func->lineBase;

        // x / y becomes x * (1 / y)
        if (tls_0.state.field_f5b4 && (t->type.bits & 0x1f000) == 0x5000 && t->opcode == 0x534) {
            if (!(Read_kind(t->src) == 8 && _FMcompare(1, (const s_realt *)((tagCONSTTUPLE *)t->src)->real, &Flone)) &&
                (Read_kind(Read_next(t->src)) == 8 || !(Read_next(t->src)->operandFlags & 0x100)) &&
                (t->src->kind != 8 || Read_kind(Read_next(t->src)) != 8)) {
                bool exact = Read_kind(Read_next(t->src)) == 8 && FPMOperationIsAllowed((FPMOperation)7) &&
                             FPMIsPowTwo(t->src->next);
                bool allowed;
                if (FPMOperationIsAllowed((FPMOperation)6))
                    allowed = true;
                else
                    allowed = false;
                if (exact || allowed) {
                    next = Tuple::MakeTmpBinary(0x534, t->type, Tuple::MakeFloatConst(t->type, &Flone),
                                                t->src->next, Tuple::InsertBefore, t);
                    Tuple::ReplaceSrc(t, t->src->next, next->dst);
                    t->opcode = MapOpcode(0x52e);
                    continue;
                }
            }
        }

        for (Tuple *s = t->src; s; s = s->next) {
            if (IsMemory(s)) {
                if (s->opcode != 0x4fe)
                    FoldDisplacement(t, s);
                else if (initializers)
                    GoptTrackInitializerReferenced(func, s);
                continue;
            }
            if (IS_TEMP_REG(s) && !s->sym->def && !(t->flags & 0x40)) {
                tagSYM *sym = s->sym;
                if (!(sym->flagsB & 4)) {
                    if (!sym->useBlock)
                        sym->useBlock = block;
                    else if (t->get_kind() != 0x13) {
                        if (sym->useBlock != block)
                            sym->flagsB |= 4;
                        else if (sym->defBlock && sym->defBlock != block)
                            sym->flagsB |= 4;
                    }
                }
                continue;
            }
            if (initializers && Read_kind(s) == 2)
                GoptTrackInitializerReferenced(func, s);
        }

        for (Tuple *d = t->dst; d; d = d->next) {
            if (IsMemory(d)) {
                if (d->opcode != 0x4fe) {
                    Tuple *value = Tuple::MakeIntConst(g_103e7920, d->field_38);
                    Tuple *load = Tuple::MakeTmpUnary(0x512, g_103e7920, value, Tuple::InsertBefore, t);
                    if (Read_cseState(t) == 0x12)
                        load->cseState = 0x12;
                    d->opcode = MapOpcode(0x4fe);
                    d->field_38 = 0;
                    d->src = Tuple::Copy(load->dst, POOL_0);
                    d->src->operandFlags |= 0x80;
                    d->src->operandFlags |= 0x40;
                    Tuple::AppendSrcMemRefRegs(t, d);
                }
            } else if (IS_TEMP_REG(d) && !d->sym->def) {
                tagSYM *sym = d->sym;
                if (!(sym->flagsB & 4)) {
                    if (!sym->defBlock)
                        sym->defBlock = block;
                    else if (!(t->opcode == 0x510 && IsConstant(t->src))) {
                        if (sym->defBlock != block || (sym->useBlock && sym->useBlock != block))
                            sym->flagsB |= 4;
                    }
                }
            }
        }

        // a remainder by a constant that is no power of two: a - (a / b) * b
        TupleType type = t->type;
        if (IsIntegerType(type) && t->opcode == 0x535) {
            if (!HAS_DEF(Read_src(t)) && IsConstant(Read_src(t)->next)) {
                if ((our_abs64(((tagCONSTTUPLE *)Read_src(t)->next)->value) <= 0 ||
                     LowerBits((tagCONSTTUPLE *)t->src->next) != 0) &&
                    !Read_src(t)->next->next) {
                    Tuple *divisor = Read_src(t)->next;
                    Tuple *quotient = Tuple::MakeTmpBinary(0x534, type, Read_src(t), divisor, Tuple::InsertBefore, t);
                    if (!MsIntConsiderDiv(quotient)) {
                        Tuple::Remove(quotient, 0);
                        continue;
                    }
                    SET_SYM_DEF(Read_dst(quotient), quotient);
                    next = quotient;
                    Tuple *product = Tuple::MakeTmpBinary(0x52e, type, quotient->dst, divisor,
                                                          Tuple::InsertBefore, t);
                    SET_SYM_DEF(Read_dst(product), product);
                    t->opcode = MapOpcode(0x52d);
                    *(unsigned char *)&quotient->field_38 |= 1;
                    *(unsigned char *)&product->field_38 |= 1;
                    *(unsigned char *)&t->field_38 |= 1;
                    Tuple::ReplaceSrc(t, divisor, product->dst);
                    continue;
                }
            }
        }

        if (t->opcode == 0x525)
            GoptCanonMbAssign(t);

        if (t->opcode == 0x511 && Tuple::HasVolatileSrc(t)) {
            if (!Tuple::HasVolatileDst(t)) {
                t->opcode = MapOpcode(0x512);
            } else {
                Tuple *src = t->src;
                Tuple *load = Tuple::Volatilize(
                    Tuple::MakeTmpUnary(0x512, src->type, src, Tuple::InsertBefore, t), 0);
                if (Read_cseState(t) == 0x12)
                    load->cseState = 0x12;
                if (src->flags & 0x80)
                    load->set_isGcPtrRef(1);
                Tuple::ReplaceSrcMemOpt(t, src, load->dst);
                GoptCheckTooCheapCse(load);
            }
        }

        if (t->type.BaseType() != 6 && t->type.BaseType() != 7) {
            if (t->opcode == 0x510) {
                if (IS_TEMP_REG(t->dst) && IS_TEMP_REG(t->src))
                    t->dst->sym->flagsB |= t->src->sym->flagsB & 4;
                if (Read_kind(t->dst) == 2 || Read_kind(t->src) == 2) {
                    tagSYMINFO *dstInfo = 0;
                    if (IS_TEMP_REG(t->dst) && !HAS_DEF(t->dst)) {
                        dstInfo = t->dst->sym->info;
                        TOUCH(dstInfo);
                        dstInfo->defs = GoptListPush(dstInfo->defs, t);
                    }
                    tagSYMINFO *srcInfo = 0;
                    if (IS_TEMP_REG(t->src) && !HAS_DEF(t->src)) {
                        srcInfo = t->src->sym->info;
                        TOUCH(srcInfo);
                        srcInfo->uses = GoptListPush(srcInfo->uses, t);
                    }
                    if (dstInfo && srcInfo)
                        srcInfo->copies = GoptListPush(srcInfo->copies, dstInfo);
                }
            } else {
                // a temporary with no single definition: give the instruction a new one and copy it
                Tuple *dst = t->dst;
                if (dst && optimize && !HAS_DEF(dst) && IS_TEMP_REG(dst)) {
                    TupleType dstType = dst->type;
                    if (dstType.BaseType() != 6 && dstType.BaseType() != 7 &&
                        !(t->kind == 0xe && GoptIsExpressionRootCallInstruction(t))) {
                        Tuple *tmp = Tuple::MakeTmpReg(dstType);
                        Tuple *copy = Tuple::MakeUnary(0x510, dstType, dst, tmp, Tuple::InsertAfter, t);
                        next = copy;
                        if (Read_cseState(t) == 0x12)
                            copy->cseState = 0x12;
                        Tuple::ReplaceDst(t, dst, tmp);
                        tmp->sym->def = t;
                        copy->flags |= 0x40;
                    }
                }
            }
        }

        // the same for the sources, which are copied before the instruction
        bool first = true;
        for (Tuple *s = t->src; s; s = s->next) {
            if (s->operandFlags & 0x80) {
                if (IsVolatileOperand(s))
                    continue;
                if (IsMemory(s) && s->src && Tuple::HasVolatile(s->src))
                    continue;
            }
            if (t->opcode == 0x510 && !(s->operandFlags & 0x80))
                continue;
            if (optimize && !HAS_DEF(s) && IS_TEMP_REG(s) && s->type.BaseType() != 6 && s->type.BaseType() != 7) {
                TupleType sType = s->type;
                Tuple *tmp = Tuple::MakeTmpReg(sType);
                Tuple *copy = Tuple::MakeUnary(0x510, sType, tmp, s, Tuple::InsertBefore, t);
                tagSYMINFO *info = s->sym->info;
                TOUCH(info);
                info->uses = GoptListPush(info->uses, copy);
                if (Read_cseState(t) == 0x12)
                    copy->cseState = 0x12;
                s = Tuple::ReplaceSrc(t, s, tmp);
                tmp->sym->def = copy;
                if (first) {
                    next = copy;
                    first = false;
                }
                copy->flags |= 0x40;
            }
        }

        if (t->type.BaseType() != 6 && t->type.BaseType() != 7) {
            if (t->opcode == 0x510 && HAS_DEF(t->dst) && t->src->kind == 6 &&
                !(IS_TEMP_REG(t->src->src) && !t->src->src->sym->def) && !(t->src->operandFlags & 0x100)) {
                t->opcode = MapOpcode(0x512);
            } else {
                // each memory source is loaded into a register first
                for (Tuple *s = t->src; s; s = s->next) {
                    if (!IsLeaf(s))
                        continue;
                    if (IsVolatileOperand(s))
                        continue;
                    if (IsMemory(s) && s->src && IsVolatileOperand(s->src))
                        continue;
                    if (s->kind == 6) {
                        TupleType sType = s->type;
                        tagSYM *sym = SymMakeTmpReg(sType);
                        Tuple *p = tls_0.state.freeRegTuples;
                        if (p) {
                            tls_0.state.freeRegTuples = p->next;
                            memset(p, 0, sizeof(RegTuple));
                        } else {
                            p = (Tuple *)getmem(0, sizeof(RegTuple));
                        }
                        __assume(p != 0);
                        p->field_e |= 1;
                        p->kind = 1;
                        RegTuple *reg = ::new(p) RegTuple;
                        reg->sym = sym;
                        reg->reg = sym;
                        reg->opcode = 0x4fb;
                        reg->type = sType;
                        Tuple *load = Tuple::MakeUnary(0x512, sType, (Tuple *)reg, s, Tuple::InsertBefore, t);
                        reg->sym->def = load;
                        if (Read_cseState(t) == 0x12)
                            load->cseState = 0x12;
                        if (s->flags & 0x80)
                            load->set_isGcPtrRef(1);
                        Tuple *replaced = Tuple::ReplaceAndUnlinkSrc(t, s, load->dst);
                        Tuple::Free(s);
                        s = replaced;
                        GoptCheckTooCheapCse(load);
                    }
                }
            }
        }

        // calls that the whole-program information says something about
        if (optimize && CGnodes.value && !tls_0.state.field_dd00 && t->kind == 0xe && tls_0.state.field_1073c != 1 &&
            !Tuple::QueryCallSideEffect(t)) {
            Tuple *dst = t->dst;
            if (!(t->dst && Tuple::CallReferenceTooBigPasIndex(t)) &&
                !(dst && (!HAS_DEF(dst) || Tuple::QuerySideEffectDst(dst)))) {
                tagSYMBOL *callee = Tuple::GetCallFeSym(t);
                if (callee && callee != func->symbol && HasInfo(callee) && !(callee->flags & 0x80) &&
                    !(callee->symbolClass == 4 && HasInfo(callee) &&
                      callee->funcInfo->bottomUp.get_ipIsNoReturn())) {
                    if (!Read_dst(t)) {
                        // nothing uses what the call computes
                        if (Read_funcInfo(callee)->bottomUp.get_ipRecursive())
                            warning(4, 0x2ce, und_namew(callee, 0));
                        if (tls_0.state.function->flags & 0x200000)
                            GoptRewriteDeadPopState(t);
                        SduRemoveNoEffect(t, 0);
                        continue;
                    }
                    bool hasMemory = false;
                    for (Tuple *d = Read_dst(t); d; d = d->next) {
                        if (Read_kind(d) == 0xb)
                            hasMemory = true;
                    }
                    if (!hasMemory && callee->funcInfo->bottomUp.get_ipHasOnlyCanCseIntrinsics()) {
                        Tuple::SetKind(t, 0x12);
                        t->opcode = MapOpcode(0x553);
                        t->intrinNum = 0xba4;
                    }
                }
            }
        }

        CheckTooCheapCse(t);

        switch (t->kind) {
        case 0x12:
            if (optimize && t->kind == 0x12) {
                switch (t->intrinNum) {
                case 0xac:
                case 0xad:
                    LoptAppendBlockMoveInitType(t, g_103e7924, 1);
                }
            }
            break;
        case 0x14:
            switch (t->opcode) {
            case 0x577:
                if (t->src && HAS_DEF(t->src)) {
                    Tuple *def = t->src->sym->def;
                    if (def->opcode == 0x53d)
                        def->opcode = MapOpcode(0x52d);
                }
                break;
            case 0x58d:
                // __assume: drop it if evaluating the condition would do anything, else keep its tree out of CSE
                if (t->inlineList) {
                    Tuple *e;
                    for (e = Tuple::GetListTail(t->inlineList); e; e = e->prev) {
                        if (e->opcode == 0x58e)
                            break;
                    }
                    Tuple *condition = e->src;
                    if ((IS_TEMP_REG(condition) && !condition->sym->def) ||
                        Tuple::QuerySideEffectHelper(condition, 1) ||
                        HasEffect(condition)) {
                        Tuple::Remove(t, 0);
                        continue;
                    }
                    Tuple *prev = t->prev;
                    t->cseState = 0x12;
                    if (HAS_DEF(condition)) {
                        SduWalkTree(condition->sym->def, GoptMarkNodesDontUse4CSE);
                        SduMoveTreeBefore(t, condition->sym->def);
                    } else if (condition->kind == 6) {
                        Tuple *base = condition->src;
                        if ((!base || HAS_DEF(base)) && (!condition->dst || HAS_DEF(condition->dst))) {
                            SduWalkTree(base->sym->def, GoptMarkNodesDontUse4CSE);
                            SduMoveTreeBefore(t, base->sym->def);
                        }
                    }
                    Tuple::UnlinkSrc(e, condition);
                    Tuple::AppendSrc(t, condition);
                    Tuple::FreeList(t->inlineList);
                    t->inlineList = 0;
                    next = prev->next;
                }
                break;
            }
            break;
        }

        if (t->kind == 0x10) {
            Tuple *def = t->src->sym->def;
            if (def->next != t)
                Tuple::MoveBefore(t, def);
        }

        // a float copy of a temporary just computed: compute into the destination
        if (t->opcode == 0x510 && (t->type.BaseType() == 6 || t->type.BaseType() == 7)) {
            Tuple *dst = t->dst;
            if (Read_kind(dst) == 2 && IS_TEMP_REG(t->src) && !(Read_operandFlags(t->dst) & 0x100) &&
                !(Read_operandFlags(dst) & 0x2000) && (t->flags & 1)) {
                Tuple *prev = t->prev;
                if ((prev->flags & 1) && prev->dst && !Tuple::CmpLeafs(prev->dst, t->src) &&
                    TupleType::EquivType(prev->type, Read_dst(t)->type) &&
                    (!tls_0.state.field_123f4 || GoptWvmCanCopyProp(t, prev))) {
                    Tuple::ReplaceDst(prev, prev->dst, t->dst);
                    if (HAS_DEF(t->src)) {
                        Tuple::Remove(t, 0);
                    } else {
                        Tuple::ReplaceDst(t, t->dst, t->src);
                        Tuple::ReplaceSrc(t, t->src, prev->dst);
                    }
                }
            }
        }
    }

    // forget the blocks the symbols were seen in
    for (tagSYMCHUNK *c = tls_0.state.symbols->chunks; c; c = c->next) {
        for (tagSYM *sym = c->symbols; sym < c->end; sym++) {
            if (sym->symKind != 0x10)
                sym->defBlock = sym->useBlock = 0;
        }
    }
}
