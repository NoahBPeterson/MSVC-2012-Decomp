// Lowering of the intrinsics of managed code (lowerw.obj).
// build: ltcg /Zc:wchar_t-
#include "accessors.h"

enum TyBaseType { TBT_INT = 2 };
enum TyFEAlign { TFA_DEFAULT = 0 };
enum tagMEMPOOL { FunctionPool = 0 };
enum { KIND_PAS = 0x0b, KIND_INTRINSIC = 0x12 };        // Tuple::kind
enum { OPERAND_VOLATILE = 0x100 };                      // Tuple::operandFlags

struct tagCORSIG;
struct tagCALLSIGNATURE;
struct tagSYM;
struct tagSYMBOL;

class TupleType {
public:
    unsigned bits;                          // bits 0..11: the size, 12..16: the base type
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    unsigned Size() const { return bits & 0xfff; }
    TyBaseType BaseType() const { return (TyBaseType)((bits >> 12) & 0x1f); }
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

class Tuple {
public:
    typedef void Insert(Tuple *where, Tuple *t);

    void *vtable;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    unsigned char flags;
    char field_e;
    unsigned char condition;
    TupleType type;                         // +0x10
    char field_14[4];
    Tuple *prev;                            // +0x18
    unsigned operandFlags;
    unsigned short line;
    char field_22[2];
    union { tagSYM *sym; tagSYMBOL *symbol; };      // +0x24
    __int64 constant;                       // +0x28
    Tuple *src, *dst;                       // +0x30
    char field_38[4];
    unsigned char alignment;                // +0x3c: the logarithm plus one
    char field_3d[5];
    unsigned char isVolatile;               // +0x42, of an intrinsic
    char field_43[5];
    unsigned short intrinNum;               // +0x48

    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *ChangeLeafType(Tuple *, TupleType);
    static void ChangeToExtract(Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static void Free(Tuple *);
    static tagCALLSIGNATURE *GetCallSignature(Tuple *);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeCall(unsigned long, TupleType, Tuple *dst, Tuple *address, unsigned char, Insert *, Tuple *where);
    static Tuple *MakeCodeAddr(unsigned long, tagSYMBOL *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, Insert *, Tuple *where);
    static Tuple *MakeUserVar(tagSYMBOL *);
    static void Remove(Tuple *, int);
    static void SetKind(Tuple *, unsigned char);
    static Tuple *UnlinkSrc(Tuple *, Tuple *);
    void set_isGcPtrRef(unsigned char);
};

struct FuncInfo {
    char field_0[4];
    tagSYMBOL *descriptor;
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                         // +0x20
    char field_24[0x30];
    union {
        FuncInfo *function;                 // +0x54
        struct {
            char field_54[1];
            tagCORSIG *signature;           // +0x55
        };
    };
};
#pragma pack(pop)

struct tagSYM {
    union { char field_0[4]; };             // of a variable's own symbol: its TupleType
    tagSYMBOL *symbol;
    char field_8[4];
    tagSYM *base;                           // +0xc
    char field_10[8];
    Tuple *definition;                      // +0x18
    char field_1c[0x14];
    unsigned char alignment;                // +0x30: the logarithm plus one
    const TupleType &type() const { return *(const TupleType *)field_0; }
};
CHECKED_READ(constant)
CHECKED_READ(definition)
CHECKED_READ(intrinNum)
CHECKED_READ(kind)
CHECKED_READ(next)

struct tagCALLDESCR {
    int field_0;
    tagCALLSIGNATURE *signature;
    tagSYMBOL *callee;
    int field_c;
};

struct tagFUNC {
    char field_0[0xe4];
    unsigned flags;
};

struct TLSSTATE {
    char field_0[0x12430];
    Tuple *position;                        // tls_12438: where WvmMakeInstr puts new instructions
};
struct ThreadBlock {
    char field_0[8];
    TLSSTATE state;
};
__declspec(thread) ThreadBlock tls_0;                                // defined here: the whole-program link knows its place

extern TupleType g_103fa10c, g_103fa118, g_103fa120, g_103fa128;    // integers and pointers
extern TupleType g_103f99c4;                                        // void

__declspec(noreturn) void assert(const unsigned short *, int);
char *getmem(unsigned pool, unsigned size);
unsigned long MapOpcode(unsigned long);
int WvmCorsigsAreSame(tagCORSIG *, tagCORSIG *);
Tuple *WvmGetIntrinArg(Tuple *);
tagCORSIG *WvmGetTypeSigIntrinsic(Tuple *, int);
void WvmLoConvert(Tuple *, unsigned char);
tagSYMBOL *WvmLoGetFuncDescrSym(tagSYMBOL *, unsigned char);
void WvmLoLoadSym(Tuple *);
void WvmLoOperand(tagFUNC *, Tuple *);
void WvmLoStoreSym(Tuple *);
tagSYMBOL *WvmLoVaIntrinConvertName(tagSYMBOL *);
Tuple *WvmMakeCall(unsigned long, TupleType, Tuple *, unsigned char, tagCALLDESCR *);
Tuple *WvmMakeInstr(unsigned long, TupleType);
void WvmMakeUnaligned(TupleType, int alignment);
Tuple *WvmMakeUnary(unsigned long, TupleType, Tuple *);
int WvmMatchFieldType(tagSYMBOL *, tagSYMBOL *);
unsigned char WvmSymRequiresIndir(tagSYM *);
unsigned char WvmTypeIsSmallMbEquivBase(TupleType, tagSYM *);

// The mask of the test survives as the result (docs/codegen.md).
static __forceinline int LeafKindMask(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int LeafKindMask(Tuple *t) { return LeafKindMask(t->kind); }

static __forceinline int MemoryKindMask(Tuple *t)
{
    int mask = (1 << t->kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int AlignmentOf(Tuple *leaf)
{
    unsigned char alignment;
    if (MemoryKindMask(leaf))
        alignment = leaf->alignment;
    else
        alignment = leaf->sym->alignment;
    return (int)(1i64 << (unsigned char)(alignment - 1));
}

// The original reads the operand twice, hence the volatile.
static __forceinline int AlignmentOfNext(Tuple *leaf)
{
    int mask = MemoryKindMask(*(Tuple *volatile *)&leaf->next);
    Tuple *next = *(Tuple *volatile *)&leaf->next;
    unsigned char alignment;
    if (mask)
        alignment = next->alignment;
    else
        alignment = next->sym->alignment;
    return (int)(1i64 << (unsigned char)(alignment - 1));
}

// The operand of the instruction that defines a temporary.
static __forceinline Tuple *DefinedBy(Tuple *leaf) { return Read_definition(leaf->sym)->src; }
static __forceinline Tuple *IntrinArg(Tuple *leaf) { return WvmGetIntrinArg(leaf->sym->definition); }

static __forceinline void MakeGcPtrUnary(unsigned long opcode, TupleType type, Tuple *src)
{
    Tuple *t = WvmMakeUnary(opcode, type, src);
    t->set_isGcPtrRef(1);
}

static __forceinline unsigned char IsVolatile(Tuple *t, Tuple *leaf)
{
    if (leaf->operandFlags & OPERAND_VOLATILE)
        return 1;
    return t->isVolatile;
}

static __forceinline Tuple *SkipCopy(Tuple *leaf)
{
    Tuple *value = DefinedBy(leaf);
    if (LeafKindMask(value) && Read_definition(value->sym))
        leaf = DefinedBy(leaf);
    return leaf;
}

// The call of an intrinsic that gives the address, or 0.
static __forceinline bool IsIntrinsicAddress(Tuple *address)
{
    return LeafKindMask(address) && Read_definition(address->sym)
        && Read_kind(Read_definition(address->sym)) == KIND_INTRINSIC;
}

static __forceinline tagCALLDESCR *NewCallDescr(tagCALLSIGNATURE *signature, tagSYMBOL *callee)
{
    tagCALLDESCR *descr = (tagCALLDESCR *)getmem(FunctionPool, sizeof(tagCALLDESCR));
    descr->field_0 = 0;
    descr->signature = signature;
    descr->callee = callee;
    return descr;
}

// Both operands converted, then the instruction 0x614.
static __forceinline void LoConvertedPair(tagFUNC *func, Tuple *t, unsigned long opcode)
{
    WvmLoOperand(func, t->src);
    WvmMakeInstr(opcode, t->type);
    WvmLoOperand(func, t->src->next);
    WvmMakeInstr(opcode, t->type);
    WvmMakeInstr(0x614, t->type);
}

// Three callees, SetKind much shortened (the whole one is in src/tuple/set_kind_b156.cpp): the original's calls of
// ChangeToExtract and Init rely on the registers and the memory that these leave alone.
void Tuple::SetKind(Tuple *t, unsigned char kind) { t->kind = kind; }

__declspec(noinline) void Tuple::ChangeToExtract(Tuple *t)
{
    SetKind(t, t->kind == 3 ? 2 : 6);
}

__declspec(noinline) void TupleType::Init(TyBaseType base, unsigned short size, TyFEAlign)
{
    bits = (base << 12) | (size & 0xfff);
}

// @ 0x100eefd0 forced 0,1,2,84^,85,86,87,88,93,203,204,81,210,97,61,89,90,91,98,99,100,101,102,3,4^,5,6,7,8,9,10,11,12,14,15,16,17,20,26,27,29,59,62,13,21,18/209,19,22,23,24,25,28,30,31,32,33,34,35,36,38,39,40,41,43,44,42,37,45,46,47,48,49,50,51,52,53,54,55,56,57,58,60,82,63,64,65,66,67,68,69,70,71,72,171,172,73,74,75,76,77,78,79,80,83,92,94,95,96,103,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118,119,120,121,122,123,124,187,188,125,126,127,128,129,130,131,132,133,134,135,137,138,139,140,141,142,143,144,145,146,147,148,149,150,151,152,153,167,136,154,156,157,158,159,160,161,162,163,164,165,166,168,205,155,169,170,173,174,175,176,177,178,179,180,181,182,183,184,185,186,189,190,191,192,193,194,195,208,196,197,198,199,200,201,202,206,207; lines docs/forced/100eefd0.txt
void WvmLoIntrin(tagFUNC *func, Tuple *t)
{
    switch (t->intrinNum) {
    case 0x18:
        WvmLoOperand(func, t->src->next);
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x619, t->type);
        break;
    case 0x96:
    case 0xac: {
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        WvmLoOperand(func, t->src->next->next);
        Tuple *leaf = t->src;
        Tuple *first = Read_next(leaf)->next->next;
        Tuple *second = 0;
        if (first && Read_kind(first) == KIND_PAS)
            first = 0;
        else
            second = first ? first->next : 0;
        int alignment, other;
        if (first && second) {
            Tuple *value = DefinedBy(first);
            if (value->kind != 7)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\lowerw.c", 0x1bcd);
            __int64 a = Read_constant(value);
            alignment = (unsigned)a < 8 ? (int)a : 8;
            value = DefinedBy(second);
            if (value->kind != 7)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\lowerw.c", 0x1bd4);
            unsigned b = (unsigned)value->constant;
            other = b < 8 ? b : 8;
        } else {
            alignment = AlignmentOf(leaf);
            other = AlignmentOfNext(leaf);
        }
        if (alignment >= other)
            alignment = other;
        WvmMakeUnaligned(g_103fa128, alignment);
        if ((t->src->operandFlags & OPERAND_VOLATILE) || (t->src->next->operandFlags & OPERAND_VOLATILE) || t->isVolatile)
            WvmMakeInstr(0x6aa, g_103f99c4);
        WvmMakeInstr(0x60b, t->type);
        return;
    }
    case 0x97:
    case 0xad: {
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        WvmLoOperand(func, t->src->next->next);
        Tuple *leaf = t->src;
        Tuple *first = Read_next(leaf)->next->next;
        if (first && first->kind == KIND_PAS)
            first = 0;
        int alignment;
        if (first && LeafKindMask(first) && Read_definition(first->sym)) {
            Tuple *value = DefinedBy(first);
            if (value->kind != 7)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\lowerw.c", 0x1c0b);
            __int64 a = Read_constant(value);
            alignment = (unsigned)a < 8 ? (int)a : 8;
        } else {
            alignment = AlignmentOf(leaf);
        }
        WvmMakeUnaligned(g_103fa128, alignment);
        if ((t->src->operandFlags & OPERAND_VOLATILE) || t->isVolatile)
            WvmMakeInstr(0x6aa, g_103f99c4);
        WvmMakeInstr(0x60c, t->type);
        return;
    }
    case 0xd8:
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x5d4, t->type);
        func->flags |= 0x1000;
        break;
    case 0xdc: {                                        // va_arg
        Tuple *list = t->src->next->next->next->next;
        Tuple *method = list->next;
        list = SkipCopy(list);
        method = SkipCopy(method);
        WvmLoOperand(func, t->src);
        tagSYMBOL *name = WvmLoVaIntrinConvertName(DefinedBy(method)->sym->symbol);
        Tuple *address = Tuple::MakeCodeAddr(0x505, name);
        Tuple *call = Tuple::MakeCall(0x545, g_103fa10c, 0, address, 0xc, Tuple::InsertBefore, t);
        Tuple::AppendSrc(call, Tuple::Copy(t->src, FunctionPool));
        tagCALLSIGNATURE *signature = Tuple::GetCallSignature(call);
        Tuple::UnlinkSrc(call, address);
        Tuple::Remove(call, 0);
        WvmMakeCall(0x61b, g_103fa118, address, 0xc, NewCallDescr(signature, name));
        WvmMakeUnary(0x6a4, g_103fa118, DefinedBy(list));
        if (!t->dst)
            WvmMakeInstr(0x671, g_103f99c4);            // the value is not used
        return;
    }
    case 0xdd: {                                        // va_start
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x69e, g_103fa10c);
        WvmLoOperand(func, t->src->next);
        Tuple *method = t->src->next->next->next->next->next;
        method = SkipCopy(method);
        tagSYMBOL *name = WvmLoVaIntrinConvertName(DefinedBy(method)->sym->symbol);
        Tuple *address = Tuple::MakeCodeAddr(0x505, name);
        Tuple *call = Tuple::MakeCall(0x545, g_103f99c4, 0, address, 0xc, Tuple::InsertBefore, t);
        Tuple::AppendSrc(call, Tuple::Copy(t->src->next, FunctionPool));
        Tuple *zero = Tuple::MakeTmpUnary(0x50d, g_103fa10c, Tuple::MakeIntConst(g_103fa10c, 0), 0, 0);
        Tuple::AppendSrc(call, zero->dst);
        Tuple::AppendSrc(call, Tuple::Copy(t->src, FunctionPool));
        tagCALLSIGNATURE *signature = Tuple::GetCallSignature(call);
        Tuple::UnlinkSrc(call, address);
        Tuple::Remove(call, 0);
        Tuple::Free(zero);
        tagCALLDESCR *descr = NewCallDescr(signature, name);
        address = Tuple::MakeCodeAddr(0x505, name);
        WvmMakeCall(0x61b, g_103fa118, address, 0xc, descr);
        return;
    }
    case 0xe9:
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        WvmMakeInstr(0x66b, t->type);
        return;
    case 0xea:
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        WvmMakeInstr(0x66d, t->type);
        return;
    case 0xeb:
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        WvmMakeInstr(0x66c, t->type);
        return;
    case 0xec:
        LoConvertedPair(func, t, 0x647);
        return;
    case 0xed:
        LoConvertedPair(func, t, 0x64d);
        return;
    case 0x17a:
        MakeGcPtrUnary(0x601, g_103fa120, IntrinArg(t->src)->src);
        break;
    case 0x17b:
        WvmLoOperand(func, t->src);
        MakeGcPtrUnary(0x672, g_103fa120, IntrinArg(t->src->next)->src);
        break;
    case 0x17c:
        WvmLoOperand(func, t->src->next);
        MakeGcPtrUnary(0x68d, g_103fa120, IntrinArg(t->src)->src);
        break;
    case 0x17e:
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x674, g_103fa118);
        break;
    case 0x21a:
        WvmLoOperand(func, t->src);
        WvmMakeUnary(0x69b, g_103f99c4, IntrinArg(t->src->next)->src);
        return;
    case 0x21b: {                                       // load an object
        Tuple *address = DefinedBy(t->src);
        unsigned char kind = address->kind;
        if (LeafKindMask(kind) && Read_definition(address->sym)
                && Read_kind(Read_definition(address->sym)) == KIND_INTRINSIC) {
            Tuple *intrinsic = Read_definition(address->sym);
            if (Read_intrinNum(intrinsic) == 0xba6) {
                Tuple *first = DefinedBy(intrinsic->src->next);
                Tuple *second = DefinedBy(t->src->next);
                if (WvmMatchFieldType(first->sym->symbol, second->sym->symbol)) {
                    WvmLoOperand(func, intrinsic->src);
                    Tuple *field = Read_definition(intrinsic->src->next->sym);
                    if (IsVolatile(t, intrinsic->src))
                        WvmMakeInstr(0x6aa, g_103f99c4);
                    WvmMakeUnary(0x691, t->type, field->src);
                    break;
                }
            } else if (Read_intrinNum(intrinsic) == 0xba7) {
                Tuple *first = DefinedBy(intrinsic->src->next->next);
                Tuple *second = DefinedBy(t->src->next);
                if (WvmMatchFieldType(first->sym->symbol, second->sym->symbol)) {
                    WvmLoOperand(func, address);
                    TLSSTATE *state = &tls_0.state;
                    __assume(state != 0);
                    Tuple *last = state->position->prev;
                    last->opcode = MapOpcode(0x683);
                    break;
                }
            }
        } else if (kind == 3 && !WvmSymRequiresIndir(address->sym)) {
            tagSYMBOL *symbol = address->sym->base->symbol;
            unsigned char same = 0;
            if (symbol && (symbol->flags & 0x2000000)
                    && WvmCorsigsAreSame(symbol->signature, WvmGetTypeSigIntrinsic(t, 0)))
                same = 1;
            tagSYM *base = address->sym->base;
            TupleType own = t->type;
            TupleType whole = base->type();
            TupleType variable(whole.BaseType(), whole.Size(), TFA_DEFAULT);
            TupleType type(own.BaseType(), own.Size(), TFA_DEFAULT);
            if (same && (variable.bits == type.bits || WvmTypeIsSmallMbEquivBase(type, base))) {
                Tuple::ChangeToExtract(address);
                Tuple::ChangeLeafType(address, type);
                WvmLoLoadSym(address);
                break;
            }
        }
        WvmLoOperand(func, t->src);
        Tuple *leaf = t->src;
        Tuple *arg = IntrinArg(leaf->next);
        if (IsVolatile(t, leaf))
            WvmMakeInstr(0x6aa, g_103f99c4);
        WvmMakeUnary(0x698, t->type, arg->src);
        break;
    }
    case 0x21c: {                                       // copy an object
        Tuple *from = DefinedBy(t->src->next);
        Tuple *to = DefinedBy(t->src);
        if (from->kind == 3 && !WvmSymRequiresIndir(from->sym)) {
            TupleType type = from->sym->type();
            if (to->kind == 3 && !WvmSymRequiresIndir(to->sym)) {
                tagSYMBOL *a = from->sym->base->symbol;
                tagSYMBOL *b = to->sym->base->symbol;
                if (a && b && (a->flags & 0x2000000) && (b->flags & 0x2000000)
                        && WvmCorsigsAreSame(a->signature, b->signature)) {
                    Tuple::ChangeToExtract(from);
                    Tuple::ChangeLeafType(from, type);
                    WvmLoLoadSym(from);
                    Tuple::ChangeToExtract(to);
                    Tuple::ChangeLeafType(to, type);
                    if ((to->operandFlags & OPERAND_VOLATILE) || t->isVolatile)
                        WvmMakeInstr(0x6aa, g_103f99c4);
                    WvmLoStoreSym(to);
                    return;
                }
            } else if (IsIntrinsicAddress(to) && Read_intrinNum(Read_definition(to->sym)) == 0xba6) {
                Tuple *intrinsic = Read_definition(to->sym);
                WvmLoOperand(func, DefinedBy(intrinsic->src));
                Tuple::ChangeToExtract(from);
                Tuple::ChangeLeafType(from, type);
                WvmLoLoadSym(from);
                if (IsVolatile(t, DefinedBy(intrinsic->src)))
                    WvmMakeInstr(0x6aa, g_103f99c4);
                WvmMakeUnary(0x692, type, DefinedBy(intrinsic->src->next));
                return;
            }
        }
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        WvmMakeUnary(0x699, g_103fa118, IntrinArg(t->src->next->next)->src);
        return;
    }
    case 0x21d:
        WvmLoOperand(func, t->src);
        MakeGcPtrUnary(0x6a0, g_103fa118, IntrinArg(t->src->next)->src);
        break;
    case 0x21e:
        WvmLoOperand(func, t->src);
        MakeGcPtrUnary(0x6a1, g_103fa118, IntrinArg(t->src->next)->src);
        break;
    case 0x21f:
    case 0x610:
        WvmMakeInstr(0x5c7, g_103f99c4);
        return;
    case 0x221: {                                       // va_end
        Tuple *method = t->src->next;
        method = SkipCopy(method);
        WvmLoOperand(func, t->src);
        tagSYMBOL *name = WvmLoVaIntrinConvertName(DefinedBy(method)->sym->symbol);
        Tuple *address = Tuple::MakeCodeAddr(0x505, name);
        Tuple *call = Tuple::MakeCall(0x545, g_103f99c4, 0, address, 0xc, Tuple::InsertBefore, t);
        Tuple::AppendSrc(call, Tuple::Copy(t->src, FunctionPool));
        tagCALLSIGNATURE *signature = Tuple::GetCallSignature(call);
        Tuple::UnlinkSrc(call, address);
        Tuple::Remove(call, 0);
        WvmMakeCall(0x61b, g_103fa118, address, 0xc, NewCallDescr(signature, name));
        return;
    }
    case 0x340:
        WvmMakeUnary(0x690, g_103fa120, IntrinArg(t->src)->src);
        return;
    case 0x535:
        WvmMakeUnary(0x6a6, g_103fa118, IntrinArg(t->src)->src);
        break;
    case 0x608:
        WvmLoOperand(func, t->src);
        MakeGcPtrUnary(0x6a2, g_103fa118, IntrinArg(t->src->next)->src);
        break;
    case 0x689: {                                       // store an object
        Tuple *address = DefinedBy(t->src);
        if (IsIntrinsicAddress(address) && Read_intrinNum(Read_definition(address->sym)) == 0xba6) {
            Tuple *intrinsic = Read_definition(address->sym);
            WvmLoOperand(func, intrinsic->src);
            WvmLoOperand(func, t->src->next);
            Tuple *arg = IntrinArg(t->src->next);
            if (IsVolatile(t, intrinsic->src))
                WvmMakeInstr(0x6aa, g_103f99c4);
            WvmMakeUnary(0x692, t->type, arg->src);
            return;
        }
        WvmLoOperand(func, t->src);
        WvmLoOperand(func, t->src->next);
        Tuple *leaf = t->src;
        Tuple *arg = IntrinArg(leaf->next->next);
        if (IsVolatile(t, leaf))
            WvmMakeInstr(0x6aa, g_103f99c4);
        WvmMakeUnary(0x69a, t->type, arg->src);
        return;
    }
    case 0x6b0:
        WvmLoOperand(func, t->src);
        WvmLoConvert(t, 1);
        return;
    case 0xba0:
        WvmLoOperand(func, t->src);
        return;
    case 0xba6:                                         // the address of a field
        WvmLoOperand(func, DefinedBy(t->src));
        WvmMakeUnary(0x695, g_103fa118, DefinedBy(t->src->next));
        return;
    case 0xba7:                                         // the address of an array's element
        WvmLoOperand(func, DefinedBy(t->src));
        WvmLoOperand(func, DefinedBy(t->src->next));
        WvmMakeUnary(0x682, g_103fa118, DefinedBy(t->src->next->next));
        return;
    case 0xba8:
        WvmLoOperand(func, t->src);
        WvmMakeUnary(0x673, g_103fa10c, IntrinArg(t->src->next)->src);
        break;
    case 0xba9:
        WvmMakeInstr(0x69e, g_103fa118);
        break;
    case 0xbaa:
        WvmLoOperand(func, t->src);
        WvmMakeUnary(0x5f1, g_103fa118, IntrinArg(t->src->next)->src);
        break;
    case 0xbab:
        WvmLoOperand(func, t->src);
        if (!t->dst)
            break;
        WvmMakeUnary(0x6a3, t->type, IntrinArg(t->src->next)->src);
        return;
    case 0xbac:
        WvmLoOperand(func, t->src);
        WvmMakeInstr(0x6a5, g_103fa118);
        break;
    case 0xbad:
        WvmLoOperand(func, t->src);
        MakeGcPtrUnary(0x6a4, g_103fa118, IntrinArg(t->src->next)->src);
        break;
    case 0xbb1: {
        Tuple *callee = DefinedBy(t->src);
        tagSYMBOL *symbol = callee->symbol;
        WvmLoGetFuncDescrSym(symbol, 0);
        WvmMakeUnary(0x693, callee->type, Tuple::MakeUserVar(symbol->function->descriptor));
        return;
    }
    case 0xbb3:
        WvmLoOperand(func, t->src);
        if (!t->dst || t->kind == KIND_PAS) {
            WvmMakeInstr(0x671, g_103f99c4);
            return;
        }
        return;
    case 0xbb5:
        WvmMakeUnary(0x708, g_103fa120, IntrinArg(t->src)->src);
        return;
    default:
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\lowerw.c", 0x2082);
    }
    if (!t->dst)
        WvmMakeInstr(0x671, g_103f99c4);                // the value is not used
}
