#include "tuple.h"

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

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

// Tuple::FindDstRegInterf (src/tuple/register_search.cpp), inlined here in the original. `state` is set after the loop
// only, and read by the caller only when something was found: the assignment makes no code, but it keeps the compiler
// from joining the loop's exit with the caller's test of the result, which the original makes again.
static __forceinline Tuple *FindDstRegInterf(Tuple *instr, tagSYM *sym, ThreadState *&state)
{
    tagSYM *base = sym->base;
    Tuple *p;
    p = instr->dst;
    if (!p)
        return 0;
    for (; p; p = p->next) {
        if (p->kind == KIND_REG) {
            tagSYM *reg = p->reg;
            if (reg && reg->base == base && Overlaps(reg, sym))
                break;
        } else if (p->kind == 10 && SbvTestBit((tagBV *)p->sym, base->number)) {
            break;
        }
    }
    state = &tls_0;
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
// @ 0x10077c70 forced 0,1,2,3,4,5,12,13,16,17,18,20,21,22,23,24,25,26,40,42,43,45,46,47,48,49,50~,39,78,79,10,6,7,8,9,14,15,19,27,28,41~,51,69,70,56,72,73,74,76,77,52,53,62,63,64,65,54,55,57,58,59,60,61,66,67,68,71/11,29,30,31,32,33,34,35,36,37,38,44,75; reg _t$1 ebx; reg _first$1 ecx; reg _second$1 ecx; frame align pad
int PpSsaALUToLea(Tuple *t, Tuple **out)
{
    if ((*(unsigned short *)&t->type & 0xfff) < 4)
        return 0;
    ThreadState *state;
    Tuple *flags = FindDstRegInterf(t, &tls_0.registers[REG_FLAGS], state);
    if (flags) {
        if (state->uses[(unsigned)flags->field_14 >> 2].count != 0)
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
    } else {
        // No code: without it the compiler knows that the opcode is 3 where the first test failed on the constant, and
        // jumps past this test. The original makes it there too.
        _ReadWriteBarrier();
        if (opcode == 0x29e && !IsConstant(NextOf(src)))
            return 0;
    }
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
        // The assignment in both arms (c2 merges them) gives the original's `or` for the high half of the -1.
        if (tls_0.options->flags & 0x40)
            offset = -1;
        else if (tls_0.field_dd08)
            offset = -1;
        else
            return 0;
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
