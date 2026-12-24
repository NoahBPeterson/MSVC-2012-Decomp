#include "tuple.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    tagSYM *base;                   // 0x0c: the full register this one is a part of
    char field_10[0x20 - 0x10];
    unsigned number;                // 0x20
    long size, offset;              // 0x24, 0x28
    char field_2c[0x64 - 0x2c];
};

struct SsaUse { Tuple **link; Tuple *instruction; };
struct SsaDefUses { unsigned count, capacity; SsaUse *list; };
struct Options { char field_0[0x398]; unsigned char flags; };
struct ThreadState {
    char field_0[0x850];
    Options *options;                                   // 0x850
    char field_854[0xdd08 - 0x854];
    int field_dd08;                                     // 0xdd08
    char field_dd0c[0x113f4 - 0xdd0c];
    tagSYM *registers;                                  // 0x113f4
    char field_113f8[0x114cc - 0x113f8];
    SsaDefUses *uses;                                   // 0x114cc: by SSA definition number
};
extern __declspec(thread) ThreadState tls_0;
extern const unsigned long RegAttrib[];

enum { REG_FLAGS = 0x161 };

// SbvTestBit (src/bitvect/sets.cpp, 0x100d3900). The whole-program link sees that it writes no memory; static, so that a
// plain build sees it too.
typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV { tagSBV *head; };

static __forceinline tagSBV *GetNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    for (tagSBV *node = bv->head; node; node = node->next)
        if (node->firstBit >= first) {
            if (node->firstBit != first)
                return 0;
            return node;
        }
    return 0;
}

static __declspec(noinline) unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetNode(bv, bit);
    if (!node)
        return 0;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}
unsigned long MapOpcode(unsigned long opcode);
int PpSsaIsAGUOperationCandidate(Tuple *t);
void PpSsaTupRemoveSrc(Tuple *t, Tuple *src);
void PpSsaTupReplaceSrc(Tuple *t, Tuple *old, Tuple *src);

static __forceinline bool Overlaps(tagSYM *a, tagSYM *b)
{
    return a == b || (a->offset < b->offset + b->size && b->offset < a->offset + a->size);
}

// Tuple::FindDstRegInterf (src/tuple/register_search.cpp), inlined here in the original.
static __forceinline Tuple *FindDstRegInterf(Tuple *instr, tagSYM *sym)
{
    tagSYM *base = sym->base;
    Tuple *p;
    p = instr->dst;
    for (; p; p = p->next) {
        if (p->kind == KIND_REG) {
            tagSYM *reg = p->reg;
            if (reg && reg->base == base && Overlaps(reg, sym))
                break;
        } else if (p->kind == 10 && SbvTestBit((tagBV *)p->sym, base->number)) {
            break;
        }
    }
    return p;
}

// The original reads these fields again for almost every test, also where nothing changed them: hence volatile.
static __forceinline Tuple *NextOf(Tuple *operand)
{
    return *(Tuple *volatile *)&operand->next;
}

static __forceinline unsigned char KindOf(Tuple *operand)
{
    return *(volatile unsigned char *)&operand->kind;
}

static __forceinline tagSYM *RegOf(Tuple *operand)
{
    return *(tagSYM *volatile *)&operand->reg;
}

// The assumption makes the compiler load the kind before it compares it.
static __forceinline bool IsConstant(Tuple *operand)
{
    unsigned char kind = KindOf(operand);
    __assume(kind <= 0x1f);
    return kind == 7;
}

static __forceinline bool IsRegister(Tuple *operand)
{
    if (KindOf(operand) != KIND_REG)
        return false;
    tagSYM *reg = RegOf(operand);
    return reg && reg->kind == 1;
}

// Plain reads: after volatile ones c2 keeps the operand in a stack slot and does not read it from its instruction again.
static __forceinline bool IsRegisterOnce(Tuple *operand)
{
    if (operand->kind != KIND_REG)
        return false;
    tagSYM *reg = operand->reg;
    return reg && reg->kind == 1;
}

// Two returns keep the masks as values (docs/codegen.md, a kind test).
static __forceinline int KindMask(unsigned char kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int LeafKind(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// The `__assume`, true because t was just read, makes the compiler shift again.
static __forceinline int MemRefKind(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// A register that the allocator must keep.
static __forceinline bool IsKept(tagSYM *reg)
{
    return reg && reg->kind == 1 && (RegAttrib[reg->number] & 4);
}

// A leaf or memory reference with a definition link, and not a register the allocator must keep.
static __forceinline bool HasDefinition(Tuple *operand)
{
    if (!LeafKind(operand) && !MemRefKind(operand))
        return false;
    if (operand->kind == KIND_REG && IsKept(RegOf(operand)))
        return false;
    Tuple *definition = operand->ud_link;
    __assume(operand != 0);
    if (!definition)
        return false;
    return true;
}

// Rewrite an addition, subtraction, increment, decrement or copy whose flags nobody reads as an address computation.
// @ 0x10077c70 open 93% regalloc: with first = t->dst read before `if (flags)` and tested there as first->next (92% as plain source, so not kept here), and reg _t$1 ebx; reg _first$1 ecx; reg _opcode$1 ecx; reg _second$1 ecx; prio _offset$1 last; recalcload _first$1 on; reg t960#1 edx; recalc t971 off; spill t971#2; frame align pad, one instruction differs besides the block order: `or [ebp-0xc], esi` for the high half of offset = -1, ours mov. c2 makes the or when offset is split otherwise (reg _offset$1#1 ecx: or [m], -1 but before the low half; spill _offset$1#1: the right pair, but the default case then takes ebx); some 50 spellings of the -1 changed nothing
int PpSsaALUToLea(Tuple *t, Tuple **out)
{
    if ((*(unsigned short *)&t->type & 0xfff) < 4)
        return 0;
    Tuple *flags = FindDstRegInterf(t, &tls_0.registers[REG_FLAGS]);
    if (flags) {
        if (tls_0.uses[(unsigned)flags->field_14 >> 2].count != 0)
            return 0;
    } else if (t->dst->next) {
        return 0;
    }
    Tuple *first = t->dst;
    if (!IsRegisterOnce(first))
        return 0;
    Tuple *src = t->src;
    if (!IsRegister(src))
        return 0;
    int opcode = *(volatile int *)&t->opcode;
    if (opcode == 3 && !IsConstant(NextOf(src))) {
        if (!(tls_0.options->flags & 0x40))
            return 0;
        Tuple *second = NextOf(src);
        if (!IsRegister(second))
            return 0;
        if (!KindMask(KindOf(second), 6) && !KindMask(KindOf(NextOf(src)), 0x60))
            return 0;
        second = NextOf(src);
        if (KindOf(second) == KIND_REG && IsKept(RegOf(second)))
            return 0;
        Tuple *definition = second->ud_link;
        __assume(second != 0);
        if (!definition)
            return 0;
    }
    if (opcode == 0x29e && !IsConstant(NextOf(src)))
        return 0;
    if (!HasDefinition(src))
        return 0;
    if (!PpSsaIsAGUOperationCandidate(t))
        return 0;

    __int64 offset;     // not set for the sum of two registers, which does not use it
    switch (t->opcode) {
    case 3:
        if (IsConstant(NextOf(src))) {
            offset = *(__int64 *)&NextOf(src)->field_28;
            PpSsaTupRemoveSrc(t, NextOf(src));
        }
        break;
    case 0x75:
        if (!(tls_0.options->flags & 0x40) && !tls_0.field_dd08)
            return 0;
        offset = -1;
        break;
    case 0xf7:
        if (!(tls_0.options->flags & 0x40) && !tls_0.field_dd08)
            return 0;
        offset = 1;
        break;
    case 0x13b:
        if (!IsRegister(src))
            return 0;
        if (t->dst->reg->base == src->reg->base)
            return 0;
        offset = 0;
        break;
    default:
        __int64 value = *(__int64 *)&NextOf(src)->field_28;
        offset = -value;
        PpSsaTupRemoveSrc(t, NextOf(src));
        break;
    }
    Tuple *dst = t->dst;
    if (NextOf(dst))
        Tuple::RemoveDst(t, NextOf(dst));
    Tuple *address;
    Tuple *operand = t->src;
    if (NextOf(operand)) {
        address = Tuple::MakeEa(0x4ff, operand->type, 0, 0, operand, operand->next);
        address->operandFlags &= ~0xf;
        PpSsaTupRemoveSrc(t, t->src->next);
    } else {
        address = Tuple::MakeEa(0x4fe, t->type, 0, (long)offset, operand, 0);
    }
    PpSsaTupReplaceSrc(t, t->src, address);
    t->opcode = MapOpcode(0x114);
    *out = t->next;
    return 1;
}
