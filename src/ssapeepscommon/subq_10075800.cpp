// build: ltcg /Zc:wchar_t-
// SSA peephole: retargets an add-immediate onto the operand that feeds it.
// Reconstructed from the disassembly of 0x10075800 in ssapeepscommon.obj.

#include "accessors.h"

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

class Tuple;
struct tagBV;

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
    tagSYM *base;                                   // 0x0c
    char pad_10[0x10];
    unsigned number;                                // 0x20
    int size;                                       // 0x24
    int offset;                                     // 0x28
    char pad_2c[0x38];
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
    union { tagBV *regs; tagSYM *sym; };             // 0x24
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
    char pad0[0x113f4 - 0x140];
    tagSYM *symTable;                               // 0x113f4: 0x64-byte register slots
    char pad1[0x114cc - 0x113f8];
    SsaDefUses *defUses;                            // 0x114cc
};

extern __declspec(thread) ThreadState tls_140;
extern const unsigned long RegAttrib[];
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
CHECKED_READ(src)
CHECKED_READ(dst)
CHECKED_READ(symTable)
CHECKED_READ(block)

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
    return Read_defUses(&tls_140)[number].count;
}

// The assertion makes the store take the four bits out first.
static __forceinline void SetScale(Tuple *address, unsigned scale)
{
    __assume(scale <= 15);
    address->scale = scale;
}

// The uses of a definition. The pointer is advanced: an index gives the address the other way round.
static __forceinline SsaDefUses *UsesOf(unsigned number)
{
    SsaDefUses *uses = Read_defUses(&tls_140);
    uses += number;
    return uses;
}

// Make `t` the instruction that defines the operand with that number.
static __forceinline void SetDef(Tuple *operand, unsigned number, Tuple *t)
{
    operand->set_ssa_DefNo(number);
    operand->field_14 = (operand->field_14 & ~1u) | 2;
    operand->prev = t;
}

// The link knows these callees: FindDstRegInterf writes no memory, so t->src is still known after a call of it, and
// set_ssa_DefNo leaves ecx alone. SbvTestBit is a stand-in that only reads, as the original does.
struct SbvNode { SbvNode *next; unsigned long base; unsigned long bits[1]; };
struct tagBV { SbvNode *first; };
__declspec(noinline) unsigned char SbvTestBit(tagBV *bv, unsigned long bit)
{
    unsigned long base = bit & ~31;
    for (SbvNode *n = bv->first; n; n = n->next)
        if (n->base == base)
            return (n->bits[0] >> (bit & 31)) & 1;
    return 0;
}

__forceinline bool overlaps(tagSYM *a, tagSYM *b)
{
    return a == b || (a->offset < b->offset + b->size && b->offset < a->offset + a->size);
}

__declspec(noinline) Tuple *Tuple::FindDstRegInterf(Tuple *instr, tagSYM *sym)
{
    tagSYM *base = sym->base;
    Tuple *p;
    for (p = instr->dst; p; p = p->next) {
        if (p->kind == 1) {
            tagSYM *reg = p->reg;
            if (reg && reg->base == base && overlaps(reg, sym))
                break;
        } else if (p->kind == 10 && SbvTestBit(p->regs, base->number)) {
            break;
        }
    }
    return p;
}

__declspec(noinline) void Tuple::set_ssa_DefNo(unsigned value)
{
    field_14 = (field_14 & 3) | (value << 2);
}
// Another caller, so that the link does not fold a value into set_ssa_DefNo.
void set_ssa_DefNo_elsewhere(Tuple *t, unsigned value) { t->set_ssa_DefNo(value); }

// a = b + c; d = a + e  becomes  a = b + e; d = a + c where that shortens the
// longer chain of dependent instructions. `t` is the first, an addition of a
// constant or an address computation; the second is the only use of its result.
// @ 0x10075800 forced 0,1,2,3,6,145,146,18,19,4,5,14,20,22,23,24,25,26,27,28,29,30,31,33,34,35,36,37,38,39,40,41,42,46,47,48,49,50,65,66,67,68,69,71,72,74,76,77,78,79,80,81,82,83~,7,9,10,13,45~,15,16,8,17,21~,51,52,53,55,56,57,58,59,60,61,62,63,64,85,84,86,87,88,89,90,91,92,93,94,101,102,103,104,105,106,139,140,142,95,96,97,98,99,100,11,12,73,141,117,138,144,143,107,108,109,110,116,54~,118,119,124,125,127,128,129,126,130,134,136,137,133,70~,111/32,75,112,113,114,115,120,121,122,123,131,135,43,44,132; cse L83#2 off; prio _scaled$1 first; prio _before$1 first
int __fastcall PpSsaRetargetAddImmed(Tuple *t, Tuple **out)
{
    Tuple *dst = t->dst;
    Tuple *src = t->src;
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
        if (Read_reg(dst)->base != Read_reg(src)->base)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\ssapeepscommon.c", 0x183f);
    } else if (Read_reg(dst)->base == Read_reg(src)->base) {
        return 0;
    }

    unsigned resultNumber = dst->field_14 >> 2;
    if (Read_defUses(&tls_140)[resultNumber].count != 1)
        return 0;
    if (!isAddress && UseCount(Tuple::FindDstRegInterf(t, &tls_140.symTable[REG_FLAGS])) != 0)
        return 0;

    Tuple **usedOperand = UsesOf(resultNumber)->list->operand;
    Tuple *use = UsesOf(resultNumber)->list->use;
    Tuple *other;                   // the other operand of the use
    if (use->opcode == OP_ADD) {
        if (UseCount(Tuple::FindDstRegInterf(use, &tls_140.symTable[REG_FLAGS])) != 0)
            return 0;
        if (*usedOperand != use->src)
            return 0;
        other = use->src->next;
        if (!HasSsaDef(other) || !IsReg(other))
            return 0;
        if (Read_reg(dst)->base == Read_reg(other)->base)
            return 0;
    } else if (use->opcode == OP_LEA) {
        Tuple *ea = use->src;
        if (ea->kind != KIND_EA || ea->opcode != EA_BASE_INDEX)
            return 0;
        if (isAddress && t->src->opcode == EA_INDEX && ea->scale)
            return 0;
        if (*usedOperand == Read_src(ea))
            other = Read_dst(ea);
        else
            other = Read_src(ea);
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
            if (!before || !(before->flags & 1) || before->block != Read_block(use))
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
                Tuple *scaled = Tuple::MakeEa(EA_BASE, t->src->type, 0, (long)(delta << scale), other, 0);
                scaled->scale = 0;
                Tuple *srcCopy = Tuple::Copy(src, MEMPOOL_DEFAULT);
                Tuple::ReplaceSrc(t, t->src, scaled);
                Tuple *oldEa = use->src;
                sum = Tuple::MakeEa(EA_BASE_INDEX, oldEa->type, oldEa->indirectSym, oldEa->offset, dst, srcCopy);
                sum->scale = scale;
                Tuple::ReplaceSrc(use, use->src, sum);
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
                Tuple *oldEa = use->src;
                sum = Tuple::MakeEa(EA_BASE_INDEX, oldEa->type, oldEa->indirectSym, oldEa->offset, dst, copy);
                sum->scale = sumScale;
                Tuple::ReplaceSrc(use, use->src, sum);
            }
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
            SetScale(address, use->src->scale);
            if (t->opcode == OP_ADD || t->opcode == OP_SUB)
                Tuple::RemoveSrc(t, t->src);
            Tuple::AppendSrc(t, address);
            t->opcode = MapOpcode(OP_LEA);
            Tuple *oldEa = use->src;
            Tuple *sum = Tuple::MakeEa(EA_BASE_INDEX, oldEa->type, oldEa->indirectSym, oldEa->offset, result, src);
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
                if (t->opcode == OP_INC) {
                    Tuple::AppendSrc(t, Tuple::MakeIntConst(t->type, scaled));
                    t->opcode = MapOpcode(OP_ADD);
                } else if (t->opcode == OP_ADD) {
                    Tuple::ReplaceSrc(t, t->src->next, Tuple::MakeIntConst(t->type, scaled));
                } else if (t->opcode == OP_DEC) {
                    Tuple::AppendSrc(t, Tuple::MakeIntConst(t->type, -scaled));
                    t->opcode = MapOpcode(OP_SUB);
                } else if (t->opcode == OP_SUB) {
                    Tuple::ReplaceSrc(t, t->src->next, Tuple::MakeIntConst(t->type, -scaled));
                } else {
                    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\ssapeepscommon.c", 0x190b);
                }
                Tuple *flags = Tuple::FindDstRegInterf(t, &tls_140.symTable[REG_FLAGS]);
                flags->reg = &Read_symTable(&tls_140)[REG_FLAGS];
            }
            Tuple *oldEa = use->src;
            Tuple *sum = Tuple::MakeEa(EA_BASE_INDEX, oldEa->type, oldEa->indirectSym, oldEa->offset, result, src);
            SetScale(sum, use->src->scale);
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
            Tuple *oldEa = use->src;
            Tuple *sum = Tuple::MakeEa(EA_BASE_INDEX, oldEa->type, 0, 0, dst, copy);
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
