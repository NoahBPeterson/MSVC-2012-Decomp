// SSA peephole: retargets an add-immediate onto the operand that feeds it.
// Reconstructed from the disassembly of 0x10075800 in ssapeepscommon.obj.

#include "accessors.h"

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

class Tuple;

class TupleType {
public:
    unsigned bits;                                  // 0x10: low 12 bits are the operand size
    TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

struct tagSYM {
    void *field_0;                                  // 0x00
    char pad_4[4];
    unsigned char kind;                            // 0x08
    char pad_9[3];
    unsigned field_c;                               // 0x0c
    char pad_10[0x10];
    unsigned number;                                // 0x20
    char pad_24[0x40];
};

struct SsaUse { Tuple **operand; Tuple *use; };
struct SsaDefUses { unsigned count; unsigned capacity; SsaUse *list; };

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    unsigned opcode;                                // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;                          // 0x0e
    unsigned char condition;                        // 0x0f
    TupleType type;                                 // 0x10
    unsigned field_14;                              // 0x14
    union { Tuple *prev; Tuple *udLink; };           // 0x18
    unsigned scale : 4;                             // 0x1c: of an address, the shift of its second register
    unsigned operandFlags : 28;
    unsigned short line;                            // 0x20
    unsigned short field_22;                        // 0x22
    union { int field_24; tagSYM *sym; };            // 0x24
    union {
        struct {
            union { int field_28; tagSYM *reg; };
            union { void *block; tagSYM *indirectSym; };
        };
        __int64 value;                              // 0x28
    };
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    long offset;                                    // 0x38

    static Tuple *FindDstRegInterf(Tuple *, tagSYM *);
    static Tuple *MakeEa(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *UnlinkSrc(Tuple *, Tuple *);
    static void RemoveSrc(Tuple *, Tuple *);
    static Tuple *PrependSrc(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static void RemoveDst(Tuple *, Tuple *);
    static Tuple *ReplaceDst(Tuple *, Tuple *, Tuple *);
    void set_ssa_DefNo(unsigned);
};

struct ThreadState {
    char pad0[0x113f4];
    tagSYM *symTable;                               // 0x113f4: 0x64-byte register slots
    char pad1[0x114cc - 0x113f8];
    SsaDefUses *defUses;                            // 0x114cc
};

extern __declspec(thread) ThreadState tls_state;
extern const unsigned long RegAttrib[];
extern const unsigned short g_1001ad30[];
__declspec(noreturn) void assert(const unsigned short *, int);

int __fastcall PpSsaDependencyDepth(Tuple *, int);
int __fastcall PpSsaOperandTupleIsLive(Tuple *, Tuple *);
Tuple *__fastcall ItfDefInRange(Tuple *, Tuple *, Tuple *);
Tuple *__fastcall ItfUseOrDefInRange(Tuple *, Tuple *, Tuple *);
void __fastcall SsaRemoveAllUses(Tuple *);
void __fastcall SsaAddAllUses(Tuple *);
unsigned long __fastcall MapOpcode(unsigned long);

CHECKED_READ(kind)
CHECKED_READ(reg)
CHECKED_READ(defUses)
CHECKED_READ(next)

// Tuple::opcode
enum {
    OP_ADD = 3, OP_DEC = 0x75, OP_INC = 0xf7, OP_LEA = 0x114, OP_SUB = 0x29e,
    EA_BASE = 0x4fe, EA_BASE_INDEX = 0x4ff, EA_INDEX = 0x501
};

// Tuple::kind and tagSYM::kind
enum { KIND_REG = 1, KIND_EA = 5, KIND_CONST = 7 };

enum { REG_ESP = 5, REG_FLAGS = 353 };

static __forceinline int IsRegister(Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsMemRef(Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsFixedReg(Tuple *t)
{
    return Read_kind(t) == KIND_REG && Read_reg(t) && Read_reg(t)->kind == KIND_REG &&
           (RegAttrib[Read_reg(t)->number] & 4);
}

// Whether SSA numbers the operand.
static __forceinline bool HasSsaDef(Tuple *t)
{
    return (IsRegister(t) || IsMemRef(t)) && !IsFixedReg(t) && t->prev;
}

static __forceinline bool IsReg(Tuple *t)
{
    return Read_kind(t) == KIND_REG && Read_reg(t) && Read_reg(t)->kind == KIND_REG;
}

static __forceinline bool IsConst(Tuple *t) { return Read_kind(t) == KIND_CONST; }

static __forceinline unsigned UseCount(Tuple *def)
{
    unsigned number = def->field_14 >> 2;
    return Read_defUses(&tls_state)[number].count;
}

// Make `t` the instruction that defines the operand with that number.
static __forceinline void SetDef(Tuple *operand, unsigned number, Tuple *t)
{
    operand->set_ssa_DefNo(number);
    operand->field_14 = (operand->field_14 & ~1u) | 2;
    operand->prev = t;
}

// a = b + c; d = a + e  becomes  a = b + e; d = a + c where that shortens the
// longer chain of dependent instructions. `t` is the first, an addition of a
// constant or an address computation; the second is the only use of its result.
// @ 0x10075800 open 96% layout: whole body; left are the profile's block order with the cold area, the copy of t->src in ecx beside src in esi, and a zero kept in ecx at the start; of the registers, `spill t2508` (the zero), `prio _other$1 first`, `reg _other$1 esi` and `reg _usedOperand$1#1 ecx` put the first 350 instructions right but for that copy, the slots of symbol, use and other, and the index order in `list->operand`. Tried for the copy: a second local, a by-value accessor, every cse and copyprop site of the first 34 lines off; a volatile read of src gives two loads
int __fastcall PpSsaRetargetAddImmed(Tuple *t, Tuple **out)
{
    Tuple *src = t->src;
    Tuple *dst = t->dst;
    int isAddress = 0;
    __int64 delta;
    tagSYM *symbol;

    switch (t->opcode) {
    case OP_ADD:
        if (!IsConst(Read_next(t->src)))
            return 0;
        delta = Read_next(t->src)->value;
        break;
    case OP_INC:
        delta = 1;
        break;
    case OP_DEC:
        delta = -1;
        break;
    case OP_LEA:
        if (src->kind != KIND_EA)
            return 0;
        delta = src->offset;
        symbol = src->indirectSym;
        if (delta == 0 && !symbol)
            return 0;
        if (src->opcode == EA_BASE)
            src = src->src;
        else if (src->opcode == EA_INDEX)
            src = src->dst;
        else
            return 0;
        isAddress = 1;
        break;
    default:
        if (!IsConst(Read_next(t->src)))
            return 0;
        delta = -Read_next(t->src)->value;
        break;
    }

    if (!HasSsaDef(dst) || !IsReg(dst))
        return 0;
    if (Read_reg(dst)->number == REG_ESP)
        return 0;
    if (!HasSsaDef(src) || !IsReg(src))
        return 0;
    if (!isAddress) {
        if (Read_reg(dst)->field_c != Read_reg(src)->field_c)
            assert(g_1001ad30, 0x183f);
    } else if (Read_reg(dst)->field_c == Read_reg(src)->field_c) {
        return 0;
    }

    unsigned resultNumber = dst->field_14 >> 2;
    if (Read_defUses(&tls_state)[resultNumber].count != 1)
        return 0;
    if (!isAddress && UseCount(Tuple::FindDstRegInterf(t, &tls_state.symTable[REG_FLAGS])) != 0)
        return 0;

    Tuple **usedOperand = Read_defUses(&tls_state)[resultNumber].list->operand;
    Tuple *use = Read_defUses(&tls_state)[resultNumber].list->use;
    Tuple *other;                   // the other operand of the use
    if (use->opcode == OP_ADD) {
        if (UseCount(Tuple::FindDstRegInterf(use, &tls_state.symTable[REG_FLAGS])) != 0)
            return 0;
        if (*usedOperand != use->src)
            return 0;
        other = use->src->next;
        if (!HasSsaDef(other) || !IsReg(other))
            return 0;
        if (Read_reg(dst)->field_c == Read_reg(other)->field_c)
            return 0;
    } else if (use->opcode == OP_LEA) {
        other = use->src;
        if (other->kind != KIND_EA || other->opcode != EA_BASE_INDEX)
            return 0;
        if (isAddress && t->src->opcode == EA_INDEX && other->scale)
            return 0;
        if (*usedOperand == other->src)
            other = other->dst;
        else
            other = other->src;
        if (!HasSsaDef(other) || !IsReg(other))
            return 0;
    } else {
        return 0;
    }

    if (other->type.Size() != src->type.Size())
        return 0;
    if (t->type.Size() < use->type.Size())
        return 0;
    if (!use->block || use->block != t->block)
        return 0;

    if (isAddress) {
        if (ItfDefInRange(t, use->prev, other))
            return 0;
        if (ItfDefInRange(t, use->prev, src))
            return 0;
    } else {
        if (PpSsaOperandTupleIsLive(use, other)) {
            Tuple *def = other->prev;
            if (UseCount(def) != 1)
                return 0;
            Tuple *before = def->prev;
            if (!before || !(before->flags & 1) || before->block != use->block)
                return 0;
        }
        if (ItfUseOrDefInRange(t, use->prev, other))
            return 0;
    }

    int depth = PpSsaDependencyDepth(src, 8);
    int otherDepth = PpSsaDependencyDepth(other, 8);
    if (PpSsaOperandTupleIsLive(use, src))
        ++depth;
    if (PpSsaOperandTupleIsLive(use, other))
        ++otherDepth;
    if (otherDepth >= depth)
        return 0;

    SsaRemoveAllUses(t);
    SsaRemoveAllUses(use);

    if (use->opcode == OP_LEA) {
        unsigned scale = use->src->scale;
        if (isAddress) {
            Tuple *sum;
            if (t->src->opcode == EA_BASE && use->src->dst == *usedOperand) {
                // The result is scaled in the use: scale the constant instead.
                Tuple *address = Tuple::MakeEa(EA_BASE, t->src->type, 0, (long)(delta << scale), other, 0);
                address->scale = 0;
                Tuple *copy = Tuple::Copy(src, MEMPOOL_DEFAULT);
                Tuple::ReplaceSrc(t, t->src, address);
                sum = Tuple::MakeEa(EA_BASE_INDEX, use->src->type, use->src->indirectSym, use->src->offset, dst, copy);
                sum->scale = scale;
            } else {
                Tuple *address;
                unsigned sumScale;
                if (scale) {
                    address = Tuple::MakeEa(EA_INDEX, t->src->type, symbol, (long)delta, 0, other);
                    address->scale = scale;
                    sumScale = 0;
                } else {
                    address = Tuple::MakeEa(EA_BASE, t->src->type, symbol, (long)delta, other, 0);
                    sumScale = t->src->scale;
                }
                Tuple *copy = Tuple::Copy(src, MEMPOOL_DEFAULT);
                Tuple::ReplaceSrc(t, t->src, address);
                sum = Tuple::MakeEa(EA_BASE_INDEX, use->src->type, use->src->indirectSym, use->src->offset, dst, copy);
                sum->scale = sumScale;
            }
            Tuple::ReplaceSrc(use, use->src, sum);
            sum->src->set_ssa_DefNo(0);
            sum->src->field_14 &= ~3u;
            sum->src->prev = dst;
        } else if (scale && other != use->src->src) {
            // The other operand is the scaled one: `t` becomes an address computation.
            unsigned number = dst->field_14 >> 2;
            Tuple::ReplaceDst(t, dst, other);
            Tuple *result = t->dst;
            Tuple::RemoveDst(t, result->next);
            Tuple::UnlinkSrc(t, src);
            Tuple *address = Tuple::MakeEa(EA_INDEX, t->type, 0, (long)delta, 0, result);
            address->scale = use->src->scale;
            if (t->opcode == OP_ADD || t->opcode == OP_SUB)
                Tuple::RemoveSrc(t, t->src);
            Tuple::AppendSrc(t, address);
            t->opcode = MapOpcode(OP_LEA);
            Tuple *sum = Tuple::MakeEa(EA_BASE_INDEX, use->src->type, use->src->indirectSym, use->src->offset, result, src);
            Tuple::ReplaceSrc(use, use->src, sum);
            SetDef(result, number, t);
            sum->src->prev = result;
        } else {
            unsigned number = dst->field_14 >> 2;
            Tuple::ReplaceDst(t, dst, other);
            Tuple *result = t->dst;
            Tuple::UnlinkSrc(t, src);
            Tuple::PrependSrc(t, result);
            if (scale) {
                __int64 scaled = delta << scale;
                switch (t->opcode) {
                case OP_INC:
                    Tuple::AppendSrc(t, Tuple::MakeIntConst(t->type, scaled));
                    t->opcode = MapOpcode(OP_ADD);
                    break;
                case OP_DEC:
                    Tuple::AppendSrc(t, Tuple::MakeIntConst(t->type, -scaled));
                    t->opcode = MapOpcode(OP_SUB);
                    break;
                case OP_SUB:
                    scaled = -scaled;
                case OP_ADD:
                    Tuple::ReplaceSrc(t, t->src->next, Tuple::MakeIntConst(t->type, scaled));
                    break;
                default:
                    assert(g_1001ad30, 0x190b);
                }
                Tuple *flags = Tuple::FindDstRegInterf(t, &tls_state.symTable[REG_FLAGS]);
                flags->reg = &tls_state.symTable[REG_FLAGS];
            }
            Tuple *sum = Tuple::MakeEa(EA_BASE_INDEX, use->src->type, use->src->indirectSym, use->src->offset, result, src);
            sum->scale = use->src->scale;
            Tuple::ReplaceSrc(use, use->src, sum);
            SetDef(result, number, t);
            sum->src->prev = result;
        }
    } else if (isAddress) {
        unsigned scale = t->src->scale;
        if (scale) {
            Tuple *address = Tuple::MakeEa(EA_BASE, t->src->type, symbol, (long)delta, other, 0);
            Tuple *copy = Tuple::Copy(src, MEMPOOL_DEFAULT);
            Tuple::ReplaceSrc(t, t->src, address);
            Tuple *sum = Tuple::MakeEa(EA_BASE_INDEX, use->src->type, 0, 0, dst, copy);
            sum->scale = scale;
            Tuple::RemoveSrc(use, other);
            Tuple::ReplaceSrc(use, use->src, sum);
            use->opcode = MapOpcode(OP_LEA);
            Tuple::RemoveDst(use, use->dst->next);
            sum->src->field_14 &= ~3u;
            sum->src->set_ssa_DefNo(0);
            sum->src->prev = dst;
        } else {
            Tuple *address = Tuple::MakeEa(EA_BASE, t->src->type, symbol, (long)delta, other, 0);
            Tuple::ReplaceSrc(use, other, src);
            Tuple::ReplaceSrc(t, t->src, address);
        }
    } else {
        unsigned number = dst->field_14 >> 2;
        Tuple::ReplaceDst(t, t->dst, other);
        Tuple *result = t->dst;
        Tuple::UnlinkSrc(t, src);
        Tuple::UnlinkSrc(use, other);
        Tuple::PrependSrc(t, other);
        Tuple::ReplaceSrc(use, use->src, result);
        Tuple::PrependSrc(use, src);
        SetDef(result, number, t);
        use->src->next->prev = result;
    }

    SsaAddAllUses(t);
    SsaAddAllUses(use);
    *out = t;
    return 1;
}
