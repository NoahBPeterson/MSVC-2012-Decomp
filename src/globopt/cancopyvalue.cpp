// build: ltcg /O2
// Whether a value found by copy propagation may replace a source operand (globopt.obj). Returns the operand to
// put there, adjusted to the operand's place in the symbol (or shifted, for a constant), or 0.

#include "accessors.h"

class Tuple;
struct tagSYM;
struct tagBV;
enum tagMEMPOOL { Mempool_0 = 0 };

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size, bits 12..16: the base type
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned Size() const { return bits & 0xfff; }
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    int GetIndex() const;
    int CanEnreg() const;
    int CanEnregInline() const;                     // the same function, where it is inlined
};

#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    void *field_4;                                  // 0x04
    char field_8[0x2c];
    unsigned char field_34;                         // 0x34
    char field_35[0xa];
    unsigned char field_3f;                         // 0x3f: bits 1..3 a class
};
#pragma pack(pop)

struct tagSYM {
    TupleType type;                                 // 0x00
    tagSYMBOL *symbol;                              // 0x04
    unsigned char storage;                          // 0x08: 3: a temporary
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *root;                                   // 0x0c
    tagSYM *nextEquiv;                              // 0x10
    int field_14;
    Tuple *definition;                              // 0x18
    struct tagHSHENTRY *value;                      // 0x1c
    unsigned long number;                           // 0x20
    int size;                                       // 0x24
    int offset;                                     // 0x28
    char field_2c[0xe];
    unsigned short flag_3a_0 : 1;                   // 0x3a
    unsigned short flag_3a_1 : 1;
    unsigned short flag_3a_2 : 5;
    unsigned short flag_3a_7 : 1;
    char field_3c[0xc];
    tagBV *conflicts;                               // 0x48
    char field_4c[0x10];
    int field_5c;                                   // 0x5c
};

struct tagHSHENTRY {
    void *field_0;
    int opcode;                                     // 0x04
};

struct tagHASHENTRY {
    char field_0[0x10];
    tagSYM *sym;                                    // 0x10
};

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;                         // 0x00
    unsigned __int64 bits;                          // 0x04
    tagSBV *next;                                   // 0x0c
};
#pragma pack(pop)

struct tagBV {
    tagSBV *head;
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;
    unsigned char condition;                        // 0x0f
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;                                    // 0x18
    unsigned operandFlags;                          // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;
    union {                                         // 0x24
        tagSYM *sym;                                //   operands
        unsigned short intrinsic;
        struct {                                    //   instructions
            unsigned char pendingFolds;
            unsigned char cseState;
        };
    };
    union {                                         // 0x28
        __int64 value;                              //   constants (kind 7)
        tagSYM *reg;                                //   registers
    };
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    char field_38[4];
    unsigned char field_3c;                         // 0x3c

    static int CmpLeafs(Tuple *a, Tuple *b);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static void Free(Tuple *t);
    static Tuple *FindUseSym(Tuple *t, tagSYM *sym, Tuple **out);
};

struct tagINTRINSIC {
    char field_0[0x48];
    unsigned short number;                          // 0x48
};

struct CanCopyTls {
    char pad_0[0xdd8c];
    tagBV *inductionVariables;                      // 0xdd8c
    char pad_dd90[0x10];
    tagBV *cantCopyProp;                            // 0xdda0
    char pad_dda4[0x64];
    tagBV *available;                               // 0xde08
    char pad_de0c[0x4f];
    unsigned char field_de5b;                       // 0xde5b
    char pad_de5c[3];
    unsigned char inLoopOpt;                        // 0xde5f
    char pad_de60[0xe2a4 - 0xde60];
    tagBV *busy;                                    // 0xe2a4
    char pad_e2a8[0x1073c - 0xe2a8];
    int probeKind;                                  // 0x1073c
    char pad_10740[0x123f4 - 0x10740];
    int wvmMode;                                    // 0x123f4
};
__declspec(thread) CanCopyTls tls_0;

extern const unsigned __int64 BIT_masks[];
extern const int g_10002820[42];                            // per type index: whether it can live in a register

unsigned char __fastcall TyMdCanEnReg(TupleType type);
// A short form of the function in src/interf/partialinterf.cpp. Like that one it only reads, and leaves no scratch
// register alone: the caller keeps instr->opcode over the call, in its frame.
__declspec(noinline) int __fastcall ItfPartialInterf(Tuple *a, Tuple *b)
{
    for (; a; a = a->next) {
        for (Tuple *t = b; t; t = t->next) {
            if (((1 << t->kind) & 6) && ((1 << a->kind) & 6) && t->sym == a->sym && t->value <= a->value)
                return 1;
        }
    }
    return 0;
}
unsigned char __fastcall GoptIsRedundantStore(Tuple *a, Tuple *b);
// The body as in src/hash/hash.cpp: it needs no register but EAX.
__declspec(noinline) unsigned long __fastcall HshGetAssertionOpcode(unsigned char kind)
{
    switch (kind) {
        case 5: return 0x543;
        case 4: return 0x542;
        case 3: return 0x541;
        case 2: return 0x540;
        case 1: return 0x53f;
        default: return 0x544;
    }
}
void __cdecl HshMakeSrcList(unsigned int count, ...);
unsigned int __fastcall HshGetKey(unsigned long op, TupleType type);
tagHASHENTRY *__fastcall HshFindEntry(unsigned int key, unsigned long op, TupleType type);
int __fastcall GoptDetermineCondition(tagBV *available, tagSYM *cond);
void __fastcall GoptChangeSDSUtoSDMU(tagSYM *sym);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);

static __forceinline CanCopyTls *State()
{
    CanCopyTls *state = &tls_0;
    __assume(state != 0);
    return state;
}

CHECKED_READ(number)
CHECKED_READ(symbol)
CHECKED_READ(root)
CHECKED_READ(field_de5b)
CHECKED_READ(busy)
CHECKED_READ(kind)
CHECKED_READ(reg)

static __forceinline int IsFlag0(tagSYM *sym) { __assume(sym != 0); return sym->flag_3a_0; }
static __forceinline int IsFlag7(tagSYM *sym) { __assume(sym != 0); return sym->flag_3a_7; }

// The operand's kind in a set of kinds, as a mask that is tested.
static __forceinline int KindMask(Tuple *t, int kinds)
{
    int mask = (1 << Read_kind(t)) & kinds;
    return mask;
}

// The bit set functions and the loop optimiser's two tests, with their bodies: they write no memory, so the callers
// keep what they have read.
__declspec(noinline) tagSBV *__fastcall SbvGetNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    for (tagSBV *node = bv->head; node; node = node->next)
        if (node->firstBit >= first)
            return node->firstBit == first ? node : 0;
    return 0;
}

static __forceinline int TestBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = SbvGetNode(bv, bit);
    return node && (BIT_masks[bit & 63] & node->bits) != 0;
}

__declspec(noinline) unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit)
{
    for (tagSBV *node = bv->head; node; node = node->next)
        if (node->firstBit >= (bit & ~63UL))
            return node->firstBit == (bit & ~63UL) && (BIT_masks[bit & 63] & node->bits) != 0;
    return 0;
}

__declspec(noinline) unsigned char __fastcall LoptIsInductionVariableSym(tagSYM *sym)
{
    for (tagSBV *node = State()->inductionVariables->head; node; node = node->next)
        if (node->firstBit >= (sym->number & ~63UL))
            return node->firstBit == (sym->number & ~63UL) && (BIT_masks[sym->number & 63] & node->bits) != 0;
    return 0;
}

__declspec(noinline) unsigned char __fastcall LoptCantCopyPropSym(tagSYM *sym)
{
    return SbvTestBit(State()->cantCopyProp, sym->number) != 0;
}

__declspec(noinline) unsigned char __fastcall LoptCantCopyPropVariable(Tuple *t)
{
    if (((1 << t->kind) & 6) && LoptCantCopyPropSym(t->sym))
        return 1;
    return 0;
}

// The operand kinds that name a symbol (1, 2).
static __forceinline int IsSymRef(Tuple *t)
{
    return KindMask(t, 6);
}

static __forceinline int SymbolClass(tagSYMBOL *symbol)
{
    int kind = (symbol->field_3f >> 1) & 7;
    return kind;
}

static __forceinline unsigned BaseTypeOf(Tuple *t)
{
    return (t->type.bits >> 12) & 0x1f;
}

static __forceinline unsigned SizeOf(Tuple *t)
{
    return t->type.bits & 0xfff;
}

// `At` numbers the places that use a helper: each inlined copy is a function of its own, with its own branch counts.
template <int At> static __forceinline int IsFloatType(Tuple *t)
{
    unsigned type = BaseTypeOf(t);
    if (type == 6)                                  // two statements: one || would test 7 first
        return 1;
    return type == 7;
}

template <int At> static __forceinline int IsFloat(TupleType type)
{
    return type.BaseType() == 6 || type.BaseType() == 7;    // one condition: both tests stay branches when inlined
}

static __forceinline int IsInteger(TupleType type)
{
    unsigned base = (type.bits >> 12) & 0x1f;
    return (1 << base) & 0x1e;
}

static __forceinline int IsScalar(TupleType type)
{
    unsigned base = (type.bits >> 12) & 0x1f;
    return ((1 << base) & 0x1e) || base == 6 || base == 7;
}

static __forceinline int IsInductionLeaf(Tuple *t)
{
    return IsSymRef(t) && LoptIsInductionVariableSym(t->sym);
}

static __forceinline int IsRegisterOf(Tuple *t, unsigned char storage)
{
    return t->kind == 1 && Read_reg(t) && Read_reg(t)->storage == storage;
}

// The same of an operand's symbol, read again for each question.
static __forceinline int IsClass1Operand(Tuple *t)
{
    return Read_symbol(Read_root(t->sym)) && Read_symbol(Read_root(t->sym))->field_34 == 1 &&
           SymbolClass(Read_symbol(Read_root(t->sym))) == 1 && !Read_symbol(Read_root(t->sym))->field_4;
}

// The symbol's storage is of the front end's class 1 and has no field_4.
static __forceinline int IsClass1Symbol(tagSYM *sym)
{
    return sym->root->symbol && sym->root->symbol->field_34 == 1 &&
           SymbolClass(sym->root->symbol) == 1 && !sym->root->symbol->field_4;
}

// Whether one of the instruction's sources already is this value.
template <int At> static __forceinline int UsesValue(Tuple *instr, Tuple *val)
{
    for (Tuple *s = instr->src; s; s = s->next)
        if (!Tuple::CmpLeafs(s, val))
            return 1;
    return 0;
}

template <int At> static __forceinline int StartsInside(tagSYM *a, tagSYM *b)
{
    return a->offset < b->offset + b->size && b->offset < a->offset + a->size;
}

// Whether a symbol overlapping this one conflicts with the value's symbol.
static __forceinline int ConflictsWithAny(tagSYM *sym, tagSYM *valSym)
{
    for (tagSYM *p = sym->root; p; p = p->nextEquiv) {
        if (p == sym || StartsInside<1>(p, sym) || StartsInside<2>(sym, p)) {
            if (p->conflicts && SbvTestBit(p->conflicts, valSym->number))
                return 1;
        }
    }
    return 0;
}

// GetIndex leaves ECX alone, and the whole-program link lets its callers use `this` again after the call. The real one
// (0x100e0460) looks the base type and the size up in tables; this short stand-in needs EAX and EDX like it.
__declspec(noinline) int TupleType::GetIndex() const
{
    return (int)(bits / 10);
}

__forceinline int TupleType::CanEnregInline() const
{
    int index = GetIndex();
    if (TyMdCanEnReg(*this) == 1)
        return 1;
    return g_10002820[index];
}

// Whether the temporary comes from one of the two intrinsics (0xba5, 0xba6) whose result must stay where it is.
static __forceinline int IsFixedIntrinsicResult(tagSYM *valSym)
{
    Tuple *def = valSym->definition;
    if (def && Read_kind(def) == 0x12) {
        if (Read_number((tagINTRINSIC *)def) == 0xba5 || Read_number((tagINTRINSIC *)def) == 0xba6)
            return 1;
    }
    return 0;
}

// The operand is a temporary too, of the same class as the value's.
static __forceinline int IsLikeTemporary(Tuple *src, tagSYM *valSym)
{
    return IsSymRef(src) && src->sym->storage == 3 && !IsFlag0(src->sym) && !IsFlag7(src->sym) &&
           !((src->sym->field_b ^ valSym->field_b) & 4);
}

// The operand is a class 1 symbol, and the value can live in a register that nothing else needs here.
static __forceinline int IsFreeForClass1(Tuple *src, tagSYM *sym, Tuple *val, tagSYM *valSym)
{
    return IsSymRef(src) && IsClass1Operand(src) && !(IsSymRef(val) && valSym->definition) &&
           val->type.CanEnregInline() && Read_busy(State()) && !TestBit(Read_busy(State()), val->sym->number) &&
           !ConflictsWithAny(sym, valSym);
}

static __forceinline int IsFlaggedWithoutConflict(tagSYM *sym, tagSYM *valSym)
{
    return (valSym->flag_3a_0 || valSym->flag_3a_1 || valSym->flag_3a_7) &&
           (!sym->conflicts || !SbvTestBit(sym->conflicts, valSym->number));
}

// A conditional branch: the condition the new operands would test has to be decided already.
static __forceinline int BranchValueAllowed(Tuple *instr, Tuple *src, Tuple *val)
{
    if (UsesValue<2>(instr, val))
        return 1;
    if (src->operandFlags & 0x80)
        return 0;

    Tuple *left;
    Tuple *right;
    if (src == instr->src) {
        left = val;
        right = instr->src->next;
    } else {
        left = instr->src;
        right = val;
    }
    Tuple *out;
    Tuple *use = Tuple::FindUseSym(instr, instr->dst->sym, &out);
    unsigned char condition = Read_kind(use) == 0x10 ? use->field_3c : (unsigned char)(use->condition & 0x1f);
    unsigned long op = HshGetAssertionOpcode(condition);
    TupleType type = instr->type;
    HshMakeSrcList(2, left, right);
    unsigned int key = HshGetKey(op, type);
    tagHASHENTRY *entry = HshFindEntry(key, op, type);
    if (!entry || !entry->sym)
        return 0;
    int decided = GoptDetermineCondition(State()->available, entry->sym);
    if (decided <= 0)
        return 0;
    return decided <= 2;
}

// @ 0x1010f280 forced 0,69,1,2,173,3,4,5,6,7,95,8,9,10,178,11,12,13,14,15,16,17,18,19,20,138,21,22,136,23,148,24,25,162,26,27,28,29,30,151,31,32,133,33,34,35,145,36,37,112,38,116,39,120,40,41,42,43,44,45,46,47,48,49,50,51,52,63,64,65,53,54,55,57,58,59,60,66,67,68,70,71,72,73,74,75,76,77,83,78,167,79,80,81,82,84,85,86,87,88,89,90,91,92,93,94~,96,97,98,99,100,101,102,103,104,105,106,107,108,109,110,111~,113,114,115~,117,118,119,121,159,123,124,125,126,127,56~,61,62,128,180,129,130,131,132~,134,135,137~,139,140,141,142,143,144,146,147,149,122~,168,169,150,152,153,160,161~,154,155,156,157,158,163,164,165,166/170,171,172,174,175,176,177,179,181,182,183; lines docs/forced/1010f280.txt
Tuple *__fastcall GoptCanCopyValue(Tuple *instr, Tuple *src, tagSYM *sym, tagSYM *s, Tuple *val)
{
    int alreadyUsed;                                // the instruction has this value as a source already (unset with asIs)
    int asIs = 0;                                   // no need to compare the value with the operand

    if (instr->opcode == 0x53d && UsesValue<1>(instr, val)) {
        alreadyUsed = 1;
    } else {
        if (State()->inLoopOpt) {
            if (IsSymRef(val) && IsInductionLeaf(val) && LoptCantCopyPropVariable(src))
                return 0;
            if (IsSymRef(val)) {
                tagSYM *valSym = val->sym;
                if (LoptIsInductionVariableSym(valSym) && !valSym->field_5c)
                    return 0;
            }
        }
        if (State()->probeKind == 1 && instr->kind == 0xe && src == instr->src && val->kind == 4)
            return 0;
        if (IsFloatType<1>(src) && KindMask(val, 0x180))
            return 0;
        if (IsSymRef(src) && src->sym->storage == 3 && IsFloatType<2>(src)) {
            asIs = 1;
        } else {
            if (instr->opcode == 0x510 && IsFloatType<3>(instr)) {
                if (ItfPartialInterf(instr->dst, val))
                    return 0;
            }
            if (instr->opcode == 0x510 && !IsFloatType<4>(instr) &&
                (!Tuple::CmpLeafs(instr->dst, val) || GoptIsRedundantStore(instr, val))) {
                asIs = 1;
            } else {
                if (IsSymRef(val)) {
                    tagSYM *valSym = val->sym;
                    if (valSym->storage == 3) {
                        if (State()->wvmMode && IsFixedIntrinsicResult(valSym))
                            return 0;
                        if (!(State()->field_de5b && IsLikeTemporary(src, valSym)) &&
                            !(State()->field_de5b && IsFreeForClass1(src, sym, val, valSym))) {
                            if (valSym->flag_3a_0 && sym->offset - s->offset > 0)
                                return 0;
                            if (!IsFlaggedWithoutConflict(sym, valSym) && !(src->kind == 6 && src->type.CanEnreg()) &&
                                !(sym->value && sym->value->opcode == 0x512)) {
                                if (instr->opcode != 0x53d || !BranchValueAllowed(instr, src, val))
                                    return 0;
                            }
                        }
                    }
                }
                alreadyUsed = 0;
            }
        }
    }

    if (!asIs) {
        if (KindMask(val, 0x60)) {
            if (!IsFloatType<5>(val) || !IsFloatType<6>(src) || (src->operandFlags & 0x80) ||
                (unsigned short)SizeOf(src) != (unsigned short)SizeOf(val))
                return 0;
        }
        if (!alreadyUsed && IsSymRef(val) && val->sym->storage == 7 && sym->storage != 7 && !IsClass1Symbol(sym))
            return 0;

        TupleType srcType = src->type;
        TupleType valType = val->type;
        if (valType.bits != srcType.bits) {
            // For a floating-point value the operand's type is not looked at.
            if (IsInteger(valType) ? !IsScalar(srcType) : !IsFloat<1>(valType))
                return 0;
            unsigned srcSize = srcType.Size();
            if (valType.Size() < srcSize)
                return 0;
        }
        if (src->operandFlags & 0x80) {
            if (KindMask(val, 0x180) || val->kind == 4)
                return 0;
        }
        if (val->kind == 7) {
            if (srcType.BaseType() == 5 && (unsigned short)SizeOf(val) > 4)
                return 0;
            if (IsFloat<2>(srcType))
                return 0;
        }
        if (instr->cseState == 2 && KindMask(val, 0x180)) {
            Tuple *first = instr->src;
            if (KindMask(first, 0x180) || KindMask(first->next, 0x180))
                return 0;
        }
    }

    if (IsSymRef(val) && val->sym->definition) {
        if (Read_reg(val) && IsRegisterOf(val, 1))
            return 0;
        GoptChangeSDSUtoSDMU(val->sym);
    }
    if (val->operandFlags & 0x40)
        val = Tuple::Copy(val, Mempool_0);

    if (IsSymRef(val)) {
        tagSYM *valSym = val->sym;
        if (!valSym->flag_3a_0) {
            long distance = sym->offset - s->offset;
            TupleType symType = sym->type;
            val->sym = SymMakeEquiv(valSym, symType, sym->size, distance);
        }
        if ((1 << val->kind) & 6) {
            tagSYM *newSym = val->sym;
            if (newSym->storage == 3 && ((1 << src->kind) & 6) && src->sym->storage == 3 && (src->sym->field_b & 4))
                newSym->field_b |= 4;
        }
    } else if (val->kind == 7) {
        int offset = sym->offset - s->offset;
        if (offset) {
            if (sym->type.BaseType() == 1)
                val->value >>= offset * 8;
            else
                val->value = (unsigned __int64)val->value >> (offset * 8);
        }
    } else if (((1 << val->kind) & 0x18) && (unsigned short)SizeOf(src) != (unsigned short)SizeOf(val)) {
        Tuple::Free(val);
        val = 0;
    }
    return val;
}
