// RdrFinalCleanup (reader.obj): the reader's last pass over the tuples of a function. It gives pointer-typed operands
// and symbols their integer types, moves single-use expressions, expands volatile accesses and resolves the
// intrinsics that only the reader knows.
// build: ltcg /O2
#include "accessors.h"
CHECKED_READ(next)
CHECKED_READ(dst)
CHECKED_READ(sym)
CHECKED_READ(line)

enum TyBaseType { TY_INT = 1, TY_UINT = 2 };            // 3 and 4: signed and unsigned pointers, 5: float, 6 and 7: blocks
enum TyFEAlign { ALIGN_DEFAULT = 0 };
class TupleType {
public:
    union {
        unsigned bits;
        struct { unsigned size : 12, base : 5; };
        struct { unsigned sizeAndBase : 17; };
    };
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType b, unsigned short s, TyFEAlign align) { Init(b, s, align); }
    // The same constructor, where the original has Init's code in place of the call.
    static __forceinline TupleType Of(unsigned b, unsigned short s)
    {
        TupleType type;
        type.bits = (s & 0xfff) | (b & 0x1f) << 12;
        return type;
    }
    __forceinline unsigned BaseType() const { return bits >> 12 & 0x1f; }
    __forceinline int IsUnsignedPointer() const { return (bits & 0x1f000) == 0x4000; }
    __forceinline unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
    __forceinline TupleType *Checked() { __assume(this != 0); return this; }
    __forceinline unsigned ReadBits() const { const TupleType *type = this; __assume(type != 0); return type->bits; }
    __forceinline void SetSizeAndBase(const TupleType &other) { Checked()->sizeAndBase = other.sizeAndBase; }
    int CanEnreg() const;
    int GetIndex() const;
    int IsCompatibleWith(TupleType other) const;
    static bool EquivType(const TupleType &a, const TupleType &b);
    static __forceinline bool IsSame(const TupleType &a, const TupleType &b);
    __forceinline int operator==(const TupleType &other) const
    {
        int same = IsSame(*this, other);
        __assume(same <= 1);
        return same;
    }
private:
    void Init(TyBaseType b, unsigned short s, TyFEAlign align);
};

__forceinline bool TupleType::IsSame(const TupleType &a, const TupleType &b)
{
    return a.bits == b.bits;
}

class Tuple;
struct tagMOD;
struct tagCORSIG;
struct tagANNOTATION;
struct tagCALLGRAPHNODE;
struct tagFUNCINFO;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;                                     // 0x08
    char field_c[4];
    tagANNOTATION *annotations;                         // 0x10, of a label
    char field_14[0xc];
    unsigned flags;                                     // 0x20
    char field_24[4];
    unsigned hash;                                      // 0x28
    char field_2c[8];
    unsigned char kind;                                 // 0x34, 1: data, 4: function
    unsigned char storage;                              // 0x35
    char field_36[5];
    unsigned field_3b : 10, isDirect : 1, field_3c : 4, isDefined : 1, field_3d : 16;   // 0x3b
    char field_3f[0xe];
    union { unsigned token, dataToken; };               // 0x4d
    char field_51[4];
    tagCORSIG *signature;                               // 0x55
};
struct tagFUNCSYMBOL {
    char field_0[0x58];
    tagFUNCINFO *info;                                  // 0x58
};
#pragma pack(pop)
struct tagFUNCINFO {
    char field_0[4];
    tagSYMBOL *symbol;                                  // 0x04
    char field_8[0x82];
    unsigned char field_8a : 7, isPure : 1;             // 0x8a
};
struct tagSYM {
    TupleType type;                                     // 0x00
    tagSYMBOL *symbol;                                  // 0x04
    unsigned char storage;                              // 0x08
    unsigned char field_9, field_a, field_b;            // 0x09, 2: address taken; 0x0a, 8: read through; 0x0b
    tagSYM *base;                                       // 0x0c
    tagSYM *field_10;                                   // 0x10
    char field_14[4];
    Tuple *definition;                                  // 0x18, of a temporary
    char field_1c[8];
    int size;                                           // 0x24
    int offset;                                         // 0x28
    char field_2c[4];
    unsigned char alignment;                            // 0x30, log2 plus 1
    char field_31[7];
    unsigned char field_38;                             // 0x38
    char field_39[0x64 - 0x39];
};
struct tagSYMPOOL {
    tagSYMPOOL *next;                                   // 0x00
    tagSYM *end;                                        // 0x04
    int field_8;
    tagSYM symbols[1];                                  // 0x0c
};
struct tagBESYMTAB {
    char field_0[0x10];
    tagSYMPOOL *pools;                                  // 0x10
};
struct tagHASHENTRY {
    tagHASHENTRY *next;                                 // 0x00
    tagSYMBOL *key;                                     // 0x04
    int field_8;
    unsigned char field_c : 1, isKept : 1, field_c2 : 6;    // 0x0c
};
struct tagANNOTATION {
    tagANNOTATION *next;                                // 0x00
    tagSYM *sym;                                        // 0x04
};
struct tagOPTIONS {
    char field_0[0x398];
    unsigned char flags;                                // 0x398
};
struct tagFUNC {
    tagSYMBOL *symbol;                                  // 0x00
    char field_4[0x44];
    int firstLine;                                      // 0x48
    char field_4c[0x98];
    unsigned flags_e4;                                  // 0xe4
    unsigned flags_e8;                                  // 0xe8
};

#pragma pack(push, 4)                                   // the constant at 0x28 does not align the tuple to 8
class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    typedef void (*Insert)(Tuple *, Tuple *);
    Tuple *next;                                        // 0x04
    unsigned long opcode;                               // 0x08
    unsigned char kind, flags, allocationFlags, condition;  // 0x0c; flags & 1: an instruction
    TupleType type;                                     // 0x10
    char field_14[4];
    Tuple *prev;                                        // 0x18
    unsigned operandFlags;                              // 0x1c
    unsigned short line, field_22;                      // 0x20
    union { tagSYM *sym, *memorySym; };                 // 0x24
    union {
        int access;                                     // 0x28, of a memory operand
        tagSYMBOL *segment;                             // of a pragma
        __int64 value;                                  // of a constant
        struct { int field_28; Tuple *parameters; };    // 0x2c, of the function's entry
    };
    Tuple *src, *dst;                                   // 0x30
    int field_38;
    union { Tuple *list, **listPointer; };              // 0x3c, of a block of tuples in a tuple
    char field_40[2];
    unsigned char field_42;                             // 0x42
    char field_43[5];
    unsigned short intrinsic;                           // 0x48

    unsigned char get_kind();
    static void RemoveBranch(Tuple *);
    static void FreeList(Tuple *);
    static void Free(Tuple *);
    static void Unlink(Tuple *);
    static void Remove(Tuple *, int);
    static void InsertBefore(Tuple *where, Tuple *);
    static void InsertAfter(Tuple *where, Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *oldSrc, Tuple *newSrc);
    static Tuple *FindUse(Tuple *, Tuple **);
    static Tuple *FindPrevOpcodeBB(Tuple *, unsigned long);
    static Tuple *MakePragma(unsigned long);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static __int64 FixIval(__int64, TupleType);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, Insert, Tuple *);
    static Tuple *MakeTmpMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, unsigned short, Insert, Tuple *);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, unsigned short, Insert, Tuple *);
};
#pragma pack(pop)

struct ReaderState {
    char field_8[0x6ec - 8];                            // the names count from the start of the thread's block
    int field_6ec;                                      // 0x6ec
    char field_6f0[0x850 - 0x6f0];
    tagOPTIONS *options;                                // 0x850
    int field_854;
    tagHASHENTRY *functions[0x400];                     // 0x858
    char field_1858[0xdcb0 - 0x1858];
    int sourceLine;                                     // 0xdcb0
    char field_dcb4[8];
    int line;                                           // 0xdcbc
    char field_dcc0[0xdcf0 - 0xdcc0];
    unsigned char usesFloat;                            // 0xdcf0
    char field_dcf1[3];
    int optimizing;                                     // 0xdcf4
    char field_dcf8[8];
    int field_dd00;                                     // 0xdd00
    char field_dd04[0x1077c - 0xdd04];
    int hasSegmentPragma;                               // 0x1077c
    char field_10780[0x108d8 - 0x10780];
    int maxAlignment;                                   // 0x108d8
    char field_108dc[0x11534 - 0x108dc];
    tagBESYMTAB *symbols;                               // 0x11534
    char field_11538[0x123f4 - 0x11538];
    int managed;                                        // 0x123f4
    char field_123f8[0x12418 - 0x123f8];
    int unsupportedIntrinsics;                          // 0x12418
};
struct ThreadState {
    char field_0[8];
    ReaderState reader;
};
__declspec(thread) ThreadState tls_0;
// The assertion keeps the pointer a value of its own, so the fields are read at an offset from it.
static __forceinline ReaderState *State()
{
    ReaderState *state = &tls_0.reader;
    __assume(state != 0);
    return state;
}

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass, FWvmSafe, PogoMasterFlag;
extern TupleType g_103ea4b8, g_103ea4bc;
extern const TupleType g_103e818c;
extern const TupleType g_103e8188;
extern const TupleType g_103e8184;    // the 32-byte vector types
extern TupleType g_103f3884, g_103f3888, g_103f388c;    // the 16-byte vector types

int SduWalkTree2(Tuple *, unsigned char (*visit)(Tuple *, int *), int *);
Tuple *SduMoveExpr(Tuple *);
Tuple *SduRemoveNoEffectDef(Tuple *);
void SduRemoveTree(Tuple *);
void MdmTransformArgs(tagFUNC *, Tuple *);
void MdmAdjustTlsArrayBaseSafety(Tuple *, int);
bool CompilingDynamicInitializer();
Tuple *GoptFindCopyInitValue(tagFUNC *, tagSYM *, TupleType, int);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
Tuple *RdrAddVolatileAssignment(Tuple *, Tuple *, int);
Tuple *RdrConstStrcmpIntrinsic(tagFUNC *, Tuple *, unsigned);
Tuple *RdrConstMemcmpIntrinsic(tagFUNC *, Tuple *);
int RdrIsVolatileAssignToken(Tuple *);
void RdrUnlinkAndFreeArgsOf_IV_ANNOTATION(Tuple *);
void MscUnlinkAndFreeArgs(Tuple *);
int WvmIsStaticWithSideEffects(tagMOD *, unsigned);
int WvmGetUnsupportedIntrinsicFromMSIL(Tuple *);
tagCORSIG *WvmGetTypeSigCallSrc(Tuple *);
tagSYMBOL *PogoOptCodesegIntrinsicSegName(Tuple *);
tagSYMBOL *funcnewlabel(tagFUNC *);
char *getmem(unsigned, unsigned);
unsigned short *und_namew(tagSYMBOL *, int);
void __cdecl warning(unsigned, int, ...);

// Small callees with bodies (GetIndex, TyMdCanEnReg and CanEnreg simplified): it matters which registers they leave alone.

__declspec(noinline) void TupleType::Init(TyBaseType b, unsigned short s, TyFEAlign)
{
    bits = (s & 0xfff) | (b & 0x1f) << 12;
}
// Invented: a second caller, so that the link does not fold the constant base type into Init.
void InitWithBase(TupleType *type, TyBaseType b) { *type = TupleType(b, 4, ALIGN_DEFAULT); }
__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b) { return a.bits == b.bits; }
extern const int g_10002820[42];
unsigned char TyMdCanEnReg(TupleType type);
__declspec(noinline) int TupleType::GetIndex() const
{
    return bits;
}
__declspec(noinline) unsigned char TyMdCanEnReg(TupleType type)
{
    TupleType *p = &type;
    return (unsigned char)(p->bits & 1);
}
__declspec(noinline) int TupleType::CanEnreg() const
{
    int index = GetIndex();
    if (TyMdCanEnReg(*this) == 1)
        return 1;
    return g_10002820[index];
}
__declspec(noinline) unsigned char Tuple::get_kind() { return kind; }
__declspec(noinline) void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}
__declspec(noinline) void SymSetAddrTaken(tagSYM *sym)
{
    if (sym->field_9 & 2)
        return;
    for (tagSYM *s = sym->base; s; s = s->field_10)
        s->field_9 |= 2;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind < 32);
    return kind;
}
// Whether the tuple is of one of the kinds in the mask, as the mask itself: the assertion keeps c2's full-width `and`.
static __forceinline int KindMask(Tuple *t, int kinds)
{
    int mask = 1 << t->kind & kinds;
    __assume(mask <= kinds);
    return mask;
}
// The symbol of an operand: of a memory operand (kind 3) or of a register; both kinds keep it at the same place.
static __forceinline tagSYM *SymbolOf(Tuple *t) { return KindOf(t) == 3 ? t->memorySym : t->sym; }
static __forceinline tagSYM *RegisterOf(Tuple *t) { return KindOf(t) == 2 ? t->sym : t->memorySym; }
// KindMask with the kind read through KindOf: a second test of the same tuple keeps its own shift.
static __forceinline int KindMaskAgain(Tuple *t, int kinds)
{
    int mask = 1 << KindOf(t) & kinds;
    __assume(mask <= kinds);
    return mask;
}
// The instruction that sets a temporary; each use reads it again.
static __forceinline Tuple *DefinitionOf(Tuple *t)
{
    tagSYM *sym = t->sym;
    Tuple *definition = sym->definition;
    __assume(t != 0);
    return definition;
}
#define HAS_DEFINITION(t) (KindMask(t, 6) && DefinitionOf(t))

// MarkDerefed (0x100dfd50): marks the symbols that a tree reads through.
static __forceinline unsigned char MarkSources(Tuple *t, int *flag)
{
    for (Tuple *s = t->src; s; s = s->next)
        if (s->kind == 2)
            s->sym->field_a |= 8;
    if (flag)
        *flag = 0;
    return 0;
}
__declspec(noinline) unsigned char MarkDerefed(Tuple *t, int *flag) { return MarkSources(t, flag); }

// SduWalkTree2 (0x100deb20) with MarkDerefed, inlined. The helpers with a Site are called twice; as templates each call
// has a body of its own, so that the profile can count the two apart.
template<int Site> static __forceinline int MarkTreeDerefed(Tuple *t, int *flag)
{
    if (Site == 0) {
        if (MarkDerefed(t, flag))
            return 1;
    } else {
        MarkSources(t, flag);
    }
    for (Tuple *s = t->src, *next; s; s = next) {
        next = s->next;
        if (HAS_DEFINITION(s) && SduWalkTree2(DefinitionOf(s), MarkDerefed, flag))
            return 1;
    }
    return 0;
}

template<int Site> static __forceinline bool IsVector16(const TupleType &type)
{
    return type.BaseType() == 0xc && type.Size() <= 0x10
        || type.BaseType() == 0xd && type.Size() <= 0x10
        || type.BaseType() == 0xe && type.Size() <= 0x10;
}

// TupleType::IsCompatibleWith (0x100a2ad0), inlined: integers go with integers and with blocks that fit a register,
// everything else only within the vectors.
static __forceinline int IsCompatible(const TupleType &type, TupleType other)
{
    if (type.bits == other.bits)
        return 1;
    unsigned base = type.BaseType();
    int result = 1;
    if (1 << base & 0x1e) {
        if (1 << other.BaseType() & 0x1e
            || State()->managed == 0 && (other.BaseType() == 6 || other.BaseType() == 7) && other.CanEnreg()) {
            if (type.Size() == other.Size())
                return result;
        }
        result = 0;
    } else if (base == 6 || base == 7) {
        unsigned otherBase = other.BaseType();
        if (1 << otherBase & 0x1e && State()->managed == 0 && type.CanEnreg()
            || otherBase == 6 || otherBase == 7) {
            if (type.Size() == other.Size())
                return result;
        }
        result = 0;
    } else {
        if (!(TupleType::EquivType(type, g_103f3884) || TupleType::EquivType(type, g_103f3888)
              || TupleType::EquivType(type, g_103f388c) || type.BaseType() == 0xc && type.Size() <= 0x10
              || type.BaseType() == 0xd && type.Size() <= 0x10 || type.BaseType() == 0xe && type.Size() <= 0x10))
            return 0;
        if (!(TupleType::EquivType(other, g_103f3884) || TupleType::EquivType(other, g_103f3888)
              || TupleType::EquivType(other, g_103f388c) || other.BaseType() == 0xc && other.Size() <= 0x10
              || other.BaseType() == 0xd && other.Size() <= 0x10 || other.BaseType() == 0xe && other.Size() <= 0x10))
            result = 0;
    }
    return result;
}

// Makes a pointer type an integer type of its size.
template<int Site> static __forceinline void MakeInteger(TupleType &type)
{
    if (type.IsUnsignedPointer())
        type.SetSizeAndBase(TupleType(TY_UINT, type.Size(), ALIGN_DEFAULT));
    else
        type.SetSizeAndBase(TupleType::Of(TY_INT, type.Size()));
}

static __forceinline void SetIntegerFlag(tagSYM *sym)
{
    if (sym->field_38 & 1)
        sym->field_b &= ~0x20;
    else
        sym->field_b |= 0x20;
}

// The symbol of an operand whose type became an integer type: a pointer symbol changes its type too, any other symbol of
// another type gets an equivalent symbol of the new type.
template<int Site> static __forceinline void RetypeSymbol(Tuple *operand)
{
    TupleType type = operand->type;
    if (!KindMask(operand, 6))
        return;
    tagSYM *sym = operand->sym;
    sym->field_a |= 8;
    Tuple *definition = sym->definition;
    if (definition && definition->flags & 1) {
        int flag;
        MarkTreeDerefed<Site>(definition, &flag);
    }
    if (sym->type.BaseType() == 3 || sym->type.BaseType() == 4) {
        sym->type = type;
        if (sym->field_38 & 1)
            sym->field_b &= ~0x20;
        else
            sym->field_b |= 0x20;
    } else if (Site == 0) {
        if (!sym->type.IsCompatibleWith(type))
            operand->sym = SymMakeEquiv(sym, type, 0, 0);
    } else {
        if (!IsCompatible(sym->type, type))
            operand->sym = SymMakeEquiv(sym, type, 0, 0);
    }
}

// Keeps the largest alignment of the symbols in memory.
#define MAX(a, b) ((a) > (b) ? (a) : (b))
static __forceinline void RaiseAlignment(unsigned char alignment)
{
    State()->maxAlignment = (int)MAX((__int64)State()->maxAlignment, 1i64 << (unsigned char)(alignment - 1));
}
template<int Site> static __forceinline void NoteAlignment(tagSYM *sym)
{
    if (!(sym->field_b & 0x10))
        return;
    unsigned char storage = sym->storage;
    if (storage == 3 || storage == 4 || storage == 5 || storage == 6) {
        RaiseAlignment(sym->alignment);
    }
}

static __forceinline bool IsReleaseIntrinsic(Tuple *reader)
{
    Tuple *t = reader;                                  // the copy keeps the test: every reader found is one
    if (!t || t->kind != 0x12)
        return false;
    int number = t->intrinsic;
    return number >= 0xba5 && number <= 0xba6;
}

// Whether two symbols share storage.
template<int Site> static __forceinline bool Overlap(tagSYM *a, tagSYM *b)
{
    if (a->base != b->base)
        return false;
    return a == b
        || a->offset < b->offset + b->size && b->offset < a->offset + a->size;
}

// The next instruction that reads the symbol, if nothing writes it before.
static __forceinline Tuple *NextReader(Tuple *t, tagSYM *sym)
{
    for (t = t->next; t; t = t->next) {
        if (t->flags & 1) {
            for (Tuple *s = t->src; s; s = s->next)
                if (KindMask(s, 6) && (Read_sym(s) == sym || Overlap<0>(Read_sym(s), sym)))
                    return t;
        } else if (KindMask(t, 0xffe) && KindMaskAgain(t, 6) && (Read_sym(t) == sym || Overlap<1>(Read_sym(t), sym))) {
            return 0;
        }
    }
    return 0;
}

// Small fields that are taken out of their word and then tested, as in the original.
static __forceinline unsigned IsDirect(tagSYMBOL *symbol) { unsigned value = symbol->isDirect; __assume(value <= 1); return value; }
static __forceinline unsigned IsDefined(tagSYMBOL *symbol) { unsigned value = symbol->isDefined; __assume(value <= 1); return value; }
static __forceinline unsigned IsKept(tagHASHENTRY *entry) { unsigned value = entry->isKept; __assume(value <= 1); return value; }

static __forceinline tagHASHENTRY *FindFunction(ReaderState *state, tagSYMBOL *key)
{
    tagHASHENTRY *entry = state->functions[key->hash & 0x3ff];
    while (entry && entry->key != key)
        entry = entry->next;
    return entry;
}

// Whether a function is known to have no side effects.
static __forceinline bool IsPureFunction(ReaderState *state, tagFUNCINFO *info)
{
    if (state->field_dd00)
        return false;
    state = &tls_0.reader;                              // not through State(): its assertion would drop the test
    if (state && state->field_6ec && !CompilingDynamicInitializer()) {
        tagHASHENTRY *entry = FindFunction(state, info->symbol);
        if (!entry || !IsKept(entry))
            return false;
    }
    return info->isPure;
}

// Whether a call is known to have no side effects.
static __forceinline bool IsPureCall(ReaderState *state, Tuple *call)
{
    if (!CGnodes.value || state->field_dd00)
        return false;
    Tuple *callee = call->src;
    tagSYMBOL *symbol;
    if (callee->kind == 4) {
        symbol = (tagSYMBOL *)callee->sym;
    } else if (KindMask(callee, 0x1e)) {
        symbol = callee->sym->base->symbol;
        if (!symbol || !IsDirect(symbol))
            return false;
    } else {
        return false;
    }
    if (!symbol || symbol->kind != 4 || !IsDefined(symbol))
        return false;
    return IsPureFunction(State(), ((tagFUNCSYMBOL *)symbol)->info);
}

static __forceinline bool IsStaticWithSideEffects(tagSYMBOL *symbol)
{
    return symbol && symbol->kind == 1
        && symbol->flags & 0x200000
        && WvmIsStaticWithSideEffects(symbol->module, symbol->token);
}
static __forceinline int SymbolKind(tagSYMBOL *symbol) { int kind = symbol->kind; __assume(kind < 32); return kind; }
static __forceinline unsigned TokenOf(tagSYMBOL *symbol)
{
    return SymbolKind(symbol) == 1 ? symbol->dataToken : symbol->token;
}
static __forceinline bool IsWriteWithSideEffects(tagSYMBOL *symbol)
{
    return symbol && SymbolKind(symbol) == 1
        && symbol->flags & 0x200000
        && WvmIsStaticWithSideEffects(symbol->module, TokenOf(symbol));
}

// @ 0x100debc0 forced 0,1,2,33,34,35,36,37,38,39,40,41,42,46,47,48,49,50,51,52,45,53,54,55,56,57,58,124,125,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,115,116,93,94,95,96,97,98,99,100,101,102,5,313,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,4,31,32,194,195,196,197,198,199,200,201,202,203,103,104,105,106,107,108,109,110,111,3,206,207,208,209,210,222,212,213,214,215,120,121,296,297,298,299,300,318,122,123,290,59,89,90,43,44,301,128,129,130,131,118,119,127,150,151,147,148,149,354,355,356,357,358,359,137,138,139,140,141,142,143,144,145,146,171,172,173,255,256,314,315,353,158,159,160,161,162,163,164,165,166,167,168,169,231,232,233,234,235,170,179,227,181,182,183,184,185,186,187,189,190,191,192,193,220,221,288,204,205,223,224,225,226,236,253,254,272,273,274,237,238,239,188~,126,259,260,240,241,242,243,244,245,246,247,261,319,320,321,322,257,258,279,280,266,361,268,269,270,271,334,335,336,337,338,284,285,339,117,275,276,277,278,6,7,8,9,10,152,153,154,155,216,217,218,219,306,289,291,292,293,294,295,286,287,307,308,309,310,311,312,112,113,114,132,133,134,228,229,230,135,136,156,157,248,249,250,251,252,211,281,282,283,328,329,330,331,333,174,175,176,177,178,262,263,345,346,347,348,264,265,327,332,316,317,323,324,325,326,340,341,342,350,351,91,92,302,303,304,305,360,349,362,352,343,344/366,267,363,364,365,367,368,369,370,371,372,373,180,374,375,376,377,378,379,380,381,382,383,384,385,386,387,388,389,390,391,392,393,394,395,396,397,398,399,400,401,402,403,404,405,406,471,407,408,409,410,411,412,413,414,415,416,417,418,419,420,421,422,423,424,425,426,428,429,427,430,431,432,433,434,435,436,437,438,439,440,441,442,443,444,445,446,447,448,449,450,451,452,453,454,455,456,457,458,459,460,461,462,463,464,465,466,467,468,469,470; frame align pad; counts entry=97133 fill L6#1=96442/1691804 @7=691 @8=96442 L8#1=949391/838855 L12#1=7464/831391 L15#1=278608/560247 L16#1=554623/340865 @43=5624 @44=554623 L17#1=360737/534751 L17#2=207244/327507 L20#1=372810/1 @63=187437 @64=372810 L21#1=17325/355486 L21#2=27977/327509 L25#1=327508/45302 L26#1=231746/993 L27#1=878/115 L28#1=1/114 L30#1=1/113 L30#2=1/112 L36#1=68/925 L38#1=230824/922 L43#1=7909/830946 L43#2=700174/130772 L43#3=43583/5126 L51#1=43928/87174 L56#1=2558/0 L66#1=1/2557 L67#1=2557/0 L67#2=0/0 L71#1=2553/4 L71#2=1/3 L71#3=1/2 L73#1=1/1 L73#2=1/0 L89#1=1/688 L95#1=838838/17 L98#1=838585/253 L100#1=471548/367290 L100#2=367037/253 L102#1=359127/7910 L102#2=1/7909 L107#1=1327888/1388106 L107#2=549312/838794 L107#3=289526/549268 L109#1=1260000/617156 L109#2=616339/817 L112#1=394040/866777 L112#2=6612/860165 L112#3=850793/9372 L112#4=77210/332814 L116#1=1259999/818 L118#1=817/1 L121#1=1162790/98027 L124#1=1162789/0 L124#2=0/0 L130#1=1211303/49514 L130#2=1/49513 L130#3=1/49512 L130#4=2567/46945 L132#1=598446/17893 L134#1=15608/2285 L134#2=1/2284 L134#3=120/2164 L136#1=598446/0 L139#1=0/598446 L139#2=0/598446 L139#3=598446/0 L142#1=364767/1512389 L142#2=1482791/29598 L145#1=635292/1241864 L145#2=350843/891021 L145#3=9463/881558 L145#4=1/881557 L145#5=659335/222222 L145#6=114/222108 L148#1=221792/316 L150#1=1/315 L151#1=315/0 L151#2=0/0 L154#1=314/1 L156#1=315/0 L164#1=833635/5203 L169#1=0/0 @659=0 @660=0 L171#1=0/0 L171#2=0/0 L177#1=0/0 L187#1=0/0 L201#1=0/0 L201#2=0/0 L201#3=0/0 L201#4=0/0 L202#1=0/0 L220#1=1/5202 L220#2=1929/3273 L220#3=1/3272 L220#4=2038/1234 L220#5=1/1233 L233#1=559521/279317 L234#1=276488/2829 L235#1=2787/42 L237#1=232550/43938 L237#2=15080/28858 L239#1=28858/0 L239#2=0/0 L247#1=831478/496400 @855=7360 @856=831478 L248#1=1298279/29599 L248#2=1/29598 L250#1=29052/546 L257#1=549270/1 @883=289568 @884=549270 L260#1=372811/176460 L260#2=157874/18586 L260#3=5006/13580 L260#4=13580/0 L263#1=0/0 L263#2=0/0 L278#1=46810/502461 L278#2=477190/25271 L278#3=71416/665 L281#1=838838/0 L285#1=225065/613773 L285#2=607036/6737 L289#1=831478/496400 @1035=7360 @1036=831478 L291#1=1/1327877 L291#2=895500/432377 L291#3=322042/110335 L291#4=105889/4446 L291#5=317199/9289 L291#6=115177/1 L294#1=0/1 L294#2=1/0 L303#1=317639/1010239 L303#2=937490/72749 L303#3=389936/452 L306#1=560287/278551 L306#2=278551/0 L314#1=856492/92899 L315#1=92369/65453 @1179=530 @1180=92369 L316#1=137151/20671 L316#2=20648/23 L317#1=137173/1 L324#1=20648/0 L327#1=0/20648 L327#2=0/20648 L327#3=20648/0 L335#1=4232/92901 L336#1=92900/813912 @1251=1 @1252=92900 L337#1=755567/19092950 @1255=151245 @1256=755567 L338#1=19210338/638179 L340#1=120028/19090310 L340#2=19090309/1 L343#1=120028/1 v@1=1:501292,2:35104,3:163940,4:131102,6:2558,8:0,10:3747,12:689,14:0,15:423 v@2=1:3806,2:0,3:267,4:0,6:0,8:0,9:0,10:0,11:1130 v@3=1:258,2:12,4:29,5:696,6:0,7:238; lines docs/forced/100debc0.txt
void RdrFinalCleanup(tagFUNC *func, Tuple *t, int *pure, int depth)
{
    int isNested = depth > 0;
    int movePending = 0;
    int uses = 0;                                       // definitions minus uses of temporaries so far
    Tuple *next;
    for (; t; t = next) {
        next = t->next;
        if (t->flags & 1) {
            unsigned short line = Read_line(t);
            ReaderState *state = State();
            state->line = line;
            if (Read_line(t))
                state->sourceLine = Read_line(t) + func->firstLine;
            unsigned integer = TupleType::Of(TY_INT, 4).bits;   // not a TupleType: c2 would give it its register first
            if (!state->managed) {
                for (Tuple *s = t->src; s; s = s->next)
                    if (HAS_DEFINITION(s))
                        uses--;
                int defines = 0;
                for (Tuple *d = t->dst; d; d = d->next)
                    if (HAS_DEFINITION(d)) {
                        uses++;
                        defines = 1;
                    }
                if (!defines) {
                    if (movePending) {
                        if (t->kind == 0x11) {
                            if (Read_next(t->src)) {
                                Tuple *second = Read_next(t->src);
                                if (HAS_DEFINITION(second))
                                    SduMoveExpr(DefinitionOf(second));
                            }
                        } else {
                            SduMoveExpr(t);
                        }
                        if (!uses)
                            movePending = 0;
                    } else if (uses > 0) {
                        movePending = 1;
                    }
                }
            }
            if (t->type.BaseType() == 5 || t->kind == 0xe && !IsPureCall(state, t))
                *pure = 0;

            switch (t->opcode) {
            case 0x53d:
                integer = TupleType::Of(TY_UINT, 4).bits;
                break;
            case 0x545:
                if (!state->managed)
                    MdmTransformArgs(func, t);
                break;
            case 0x54e:
                Tuple *following;
                if (!isNested) {
                    following = next;
                } else {
                    next = following = t->next;
                    Tuple::FreeList(t->list);
                    t->list = 0;
                    Tuple::Unlink(t);
                    Tuple::Free(t);
                    t = 0;                              // as in the original; what follows still reads t if `next` is set
                }
                if (following) {
                    if (following->opcode == 0x546 && t->prev->opcode == 0x53d) {
                        SduRemoveNoEffectDef(t->prev->dst);
                        Tuple::RemoveBranch(following);
                        next = t->next;
                    } else if (following->kind == 0xf && t->prev->kind == 0xe && Read_dst(t->prev)) {
                        Tuple *result = Read_dst(t->prev);
                        if (HAS_DEFINITION(result)) {
                            SduRemoveNoEffectDef(result);
                            Tuple::Remove(next, 0);
                            next = t->next;
                        }
                    }
                }
                break;
            case 0x555:
            case 0x58d:
                RdrFinalCleanup(func, t->list, pure, depth + 1);
                break;
            case 0x579:
                RdrFinalCleanup(func, *t->listPointer, pure, depth + 1);
                break;
            case 0x57e:
                if (Tuple *before = Tuple::FindPrevOpcodeBB(t, 0x598)) {
                    Tuple::Unlink(before);
                    Tuple::InsertAfter(t, before);
                }
                break;
            }
            if (!t)
                continue;

            if (t->type.BaseType() == 4)
                integer = TupleType(TY_UINT, 4, ALIGN_DEFAULT).bits;
            if (t->type.BaseType() == 3 || t->type.BaseType() == 4)
                t->type.SetSizeAndBase(TupleType::Of(((const TupleType &)integer).BaseType(), t->type.Size()));
            else if (t->type.BaseType() == 5 && !isNested)
                state->usesFloat = 1;

            int isDst = 0;                              // the operands: first the sources, then the destinations
            Tuple *nextOperand;
            for (Tuple *operand = t->src; operand || isDst++ == 0 && (operand = t->dst) != 0; operand = nextOperand) {
                nextOperand = operand->next;
                if (operand->type.BaseType() == 3 || operand->type.BaseType() == 4) {
                    unsigned char kind = t->get_kind();
                    unsigned type;
                    if ((kind == 0xe || kind == 0x12 || t->opcode == 0x514) && operand != t->dst)
                        type = TupleType::Of(TY_INT, 4).bits;
                    else
                        type = integer;
                    if (operand->type.BaseType() == 4) {
                        type = TupleType(TY_UINT, ((const TupleType &)integer).Size(), ALIGN_DEFAULT).bits;
                        if (operand->kind == 7)
                            operand->value = Tuple::FixIval(operand->value, TupleType(TY_UINT, operand->type.Size(), ALIGN_DEFAULT));
                    }
                    if (operand->operandFlags & 0x80) {
                        MakeInteger<0>(operand->type);
                        RetypeSymbol<0>(operand);
                    } else if (operand->type == g_103ea4b8 && operand->kind == 7) {
                        operand->type.SetSizeAndBase((const TupleType &)type);
                    } else {
                        operand->type.SetSizeAndBase(TupleType::Of(((const TupleType &)type).BaseType(), operand->type.Size()));
                        RetypeSymbol<1>(operand);
                    }
                    if (KindOf(operand) == 6 && (operand->flags & 0x80 || !operand->src || !(operand->src->operandFlags & 0x40000)))
                        operand->access = 1;
                } else if (operand->type.BaseType() == 5) {
                    func->flags_e4 |= 0x80;
                    if (KindOf(operand) == 6 && (!operand->src || !(operand->src->operandFlags & 0x40000)))
                        operand->access = 2;
                } else if (IsVector16<0>(operand->type)) {
                    func->flags_e8 |= 0x10;
                } else if (operand->type.ReadBits() == g_103e8184.bits || operand->type.ReadBits() == g_103e8188.bits
                           || operand->type.ReadBits() == g_103e818c.bits) {
                    func->flags_e8 |= 0x20;
                }
                if (operand->kind == 2 || operand->kind == 3)
                    NoteAlignment<0>(operand->sym);
                if (state->optimizing && !isDst && !isNested && !FWvmSafe.value && operand->kind == 2
                    && !(operand->operandFlags & 0x100)) {
                    tagSYM *variable = operand->sym;
                    Tuple *value = 0;
                    if (variable->field_b & 0x80)
                        value = GoptFindCopyInitValue(func, variable, operand->type, 1);
                    if (value) {
                        if (value->kind == 4 && PogoMasterFlag.value) {
                            Tuple::Free(value);
                        } else {
                            if (operand->operandFlags & 0x80)
                                value = Tuple::MakeTmpUnary(0x510, operand->type, value, Tuple::InsertBefore, t)->dst;
                            if (!operand->type.IsCompatibleWith(value->type))
                                value = Tuple::MakeTmpUnary(0x514, operand->type, value, Tuple::InsertBefore, t)->dst;
                            Tuple::ReplaceSrc(t, operand, value);
                        }
                    }
                }
            }

            if (t->opcode == 0x553) {
                switch (t->intrinsic) {
                case 0x222: {                           // __annotation: the strings go to a label
                    tagANNOTATION *first = 0, *last = 0;
                    int isIndirect = 0;
                    for (Tuple *s = t->src; s; s = s->next) {
                        Tuple *string = s->sym->definition->src;
                        if (HAS_DEFINITION(string)) {
                            isIndirect = 1;
                            string = DefinitionOf(string)->src;
                        }
                        tagANNOTATION *annotation = (tagANNOTATION *)getmem(0, sizeof(tagANNOTATION));
                        annotation->sym = string->sym;
                        if (!first)
                            first = annotation;
                        else
                            last->next = annotation;
                        last = annotation;
                    }
                    tagSYMBOL *label = funcnewlabel(func);
                    label->storage = 0x5a;
                    label->annotations = first;
                    Tuple::InsertBefore(t, Tuple::MakeLabel(label));
                    if (isIndirect) {
                        RdrUnlinkAndFreeArgsOf_IV_ANNOTATION(t);
                        Tuple::Remove(t, 0);
                    } else {
                        MscUnlinkAndFreeArgs(t);
                        Tuple::Remove(t, 0);
                    }
                    continue;
                }
                case 0x65b:
                case 0x65c:
                    Tuple::Remove(t, 0);
                    continue;
                case 0x921:                             // __code_seg
                    if (PogoMasterFlag.value == 2 && !NoCodeGenPass.value && state->optimizing && !FWvmSafe.value) {
                        if (tagSYMBOL *segment = PogoOptCodesegIntrinsicSegName(t)) {
                            Tuple *pragma = Tuple::MakePragma(0x5a0);
                            pragma->segment = segment;
                            unsigned short pragmaLine = t->line;
                            pragma->line = pragmaLine;
                            Tuple::InsertBefore(t, pragma);
                            state->hasSegmentPragma = 1;
                        } else {
                            warning(1, 0x3c6, und_namew(func->symbol, 0));
                        }
                    }
                    SduRemoveTree(t);
                    continue;
                case 0xb9f:
                    MdmAdjustTlsArrayBaseSafety(t, !(func->flags_e4 >> 8 & 1));
                    continue;
                }
            }
            if (t->opcode == 0x553 && state->optimizing && !FWvmSafe.value && !state->managed && !PogoMasterFlag.value) {
                switch (t->intrinsic) {
                case 0xa5:
                    t = RdrConstStrcmpIntrinsic(func, t, 1);
                    break;
                case 0xaa:
                    t = RdrConstMemcmpIntrinsic(func, t);
                    break;
                case 0x34d:
                    t = RdrConstStrcmpIntrinsic(func, t, 2);
                    break;
                }
            }
            if (state->options->flags & 2) {
                if (t->opcode == 0x553) {
                    if (int unsupported = WvmGetUnsupportedIntrinsicFromMSIL(t))
                        state->unsupportedIntrinsics |= unsupported;
                } else if (KindOf(t) == 0xe && t->dst) {
                    tagSYMBOL *symbol = t->dst->sym->symbol;
                    if (symbol && !(symbol->flags & 0x2000000)) {
                        symbol->signature = WvmGetTypeSigCallSrc(t);
                        unsigned flags = symbol->flags;
                        __assume(symbol != 0);
                        symbol->flags = flags | 0x2000000;
                    }
                }
            }
            for (Tuple *s = t->src; s; s = s->next)
                if (KindOf(s) == 3 && t->opcode != 0x53d) {
                    tagSYM *sym = SymbolOf(s);
                    if (sym->base->field_10)
                        SymSetAddrTaken(sym);
                    else
                        sym->field_9 |= 2;
                }

            bool isReplaced = false;
            for (Tuple *d = t->dst; d; d = d->next) {
                tagSYM *written;
                if (state->managed && KindOf(d) == 2 && (written = RegisterOf(d))->base->symbol
                    && IsWriteWithSideEffects(written->symbol)) {
                    TupleType type = d->type;
                    Tuple *value;
                    if (type.BaseType() == 6 || type.BaseType() == 7) {
                        Tuple *size = Tuple::MakeIntConst(g_103ea4bc, type.Size());
                        size->operandFlags |= 0x40;
                        next = Tuple::MakeTmpMbUnary(0x524, type, d, size, Tuple::InsertBefore, t);
                        size->operandFlags &= ~0x40;
                        value = Tuple::MakeTmpMbUnary(0x524, type, t->src, size, Tuple::InsertBefore, t);
                    } else {
                        next = Tuple::MakeTmpUnary(0x50d, type, d, Tuple::InsertBefore, t);
                        value = Tuple::MakeTmpUnary(0x50d, type, t->src, Tuple::InsertBefore, t);
                    }
                    Tuple::MakeIntrinsic(0x553, type, 0, next->dst, value->dst, 0, 0, 0xbb4, Tuple::InsertBefore, t);
                    Tuple::Remove(t, 0);
                    isReplaced = true;                  // the pass goes on with the new instructions
                    break;
                }
                if ((d->kind == 2 || KindMask(d, 0x60)) && d->operandFlags & 0x100)
                    d = RdrAddVolatileAssignment(t, d, 0);
            }
            if (isReplaced)
                continue;

            int checkSources = 1;
            if (t->opcode == 0x50d || t->opcode == 0x524) {
                if (IsReleaseIntrinsic(NextReader(t, t->dst->sym)))
                    checkSources = 0;
            }
            for (Tuple *s = t->src; s; s = s->next) {
                if (checkSources && state->managed && (s->kind == 2 && s->sym->base->symbol || s->kind == 3)
                    && IsStaticWithSideEffects(s->sym->symbol)) {
                    TupleType type = s->type;
                    Tuple *value;
                    if (type.BaseType() == 6 || type.BaseType() == 7) {
                        Tuple *size = Tuple::MakeIntConst(g_103ea4bc, type.Size());
                        value = Tuple::MakeTmpMbUnary(0x524, type, s, size, Tuple::InsertBefore, t);
                    } else {
                        value = Tuple::MakeTmpUnary(0x50d, type, s, Tuple::InsertBefore, t);
                    }
                    value = Tuple::MakeTmpIntrinsic(0x553, type, value->dst, 0, 0, 0, 0xbb3, Tuple::InsertBefore, t);
                    s = Tuple::ReplaceSrc(t, s, value->dst);
                }
                if ((s->kind == 2 || KindMask(s, 0x60)) && s->operandFlags & 0x100)
                    s = RdrAddVolatileAssignment(t, s, 1);
            }
            if (state->managed && RdrIsVolatileAssignToken(t)) {
                Tuple *source = t->src;
                source->operandFlags &= ~0x100;
                Tuple *use = Tuple::FindUse(t, 0);
                Tuple::ReplaceSrc(use, use->src, source);
                Tuple::Remove(t, 0);
                Tuple::FindUse(use, 0)->field_42 = 1;
            }
        } else if (t->kind == 0x17) {
            for (Tuple *p = t->parameters; p; p = p->next) {
                if (p->type.BaseType() == 3 || p->type.BaseType() == 4) {
                    if (p->sym->field_38 & 1) {
                        p->sym->field_b &= ~0x20;
                    } else {
                        p->sym->field_b |= 0x20;
                        p->sym->field_a |= 8;
                    }
                    MakeInteger<1>(p->type);
                } else if (IsVector16<1>(p->type)) {
                    func->flags_e8 |= 0x10;
                } else if (p->type.ReadBits() == g_103e8184.bits || p->type.ReadBits() == g_103e8188.bits
                           || p->type.ReadBits() == g_103e818c.bits) {
                    func->flags_e8 |= 0x20;
                }
                NoteAlignment<1>(p->sym);
            }
        }
    }

    if (!isNested) {
        for (tagSYMPOOL *pool = State()->symbols->pools; pool; pool = pool->next)
            for (tagSYM *sym = pool->symbols; sym < pool->end; sym++) {
                if (sym->storage == 0x10)
                    continue;
                if (sym->type.BaseType() == 3 || sym->type.BaseType() == 4) {
                    sym->type.size = (unsigned short)sym->size;
                    sym->type.base = TY_UINT;
                    if (sym->field_38 & 1) {
                        sym->field_b &= ~0x20;
                    } else {
                        sym->field_b |= 0x20;
                        sym->field_a |= 8;
                    }
                }
            }
    }
}
