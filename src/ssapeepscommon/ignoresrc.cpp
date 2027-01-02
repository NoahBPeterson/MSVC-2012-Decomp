#include "ssa.h"

// Checked accessors: the assertions keep c2 from sharing the reads, as in the original.
static __forceinline Tuple *NextOf(Tuple *t) { __assume(t != 0); return t->next; }
static __forceinline SsaRegister *RegOf(Tuple *t) { __assume(t != 0); return (SsaRegister *)t->reg; }
static __forceinline int LowOf(Tuple *t) { __assume(t != 0); return *(volatile int *)&t->field_28; }
static __forceinline int HighOf(Tuple *t) { __assume(t != 0); return t->field_2c; }
static __forceinline unsigned char KindOf(Tuple *t) { unsigned char kind = *(volatile unsigned char *)&t->kind; __assume(t != 0); return kind; }

static __forceinline bool IsRegister(Tuple *t)
{
    if (*(volatile unsigned char *)&t->kind != 1)
        return false;
    SsaRegister *reg = RegOf(t);
    return reg && reg->kind == 1;
}

static __forceinline bool HasValue(Tuple *t, int low, int high)
{
    return LowOf(t) == low && HighOf(t) == high;
}

// The size part of a tuple's type. Compared as a class, which keeps the compare 16 bits wide.
struct TypeSize {
    unsigned short value;

    TypeSize(unsigned short v) : value(v) {}
    bool operator==(const TypeSize &other) const { return value == other.value; }
};

// By value: with the two compares written out, c2 knows that a size of 4 is not 2 and skips the second.
static __forceinline bool IsSize(TypeSize size, TypeSize want) { return want == size; }

// @ 0x1008f170 forced 0,17,18,29,30/1,2,3,4,5,19,20,21,22,23,24,25,26,27,28,10,6,7,8,9,11,12,13,14,15,16; reg _t$1 ecx; reg _src$1 edx; reg _second$1 esi; reg _size$1 ecx; cse L31#2 off
int __fastcall SsaIgnoreSrcMd(Tuple *t, Tuple *s)
{
    switch (t->opcode_u32) {
    case 0x16d: {
        Tuple *src = t->src;
        if (KindOf(NextOf(src)) != 7 || s != src)
            return 0;
        if (HasValue(NextOf(src), -1, -1))
            return 1;
        TypeSize size(t->type.Size());
        size.value &= 0xfff;
        if (IsSize(size, 4) && HasValue(NextOf(src), -1, 0))
            return 1;
        if (IsSize(size, 2) && HasValue(NextOf(src), 0xffff, 0))
            return 1;
        return 0;
    }
    case 0x1ff:
    case 0x21b:
    case 0x2b5:
    case 0x2b6:
    case 0x2b7:
    case 0x3cc:
    case 0x3e8:
    case 0x3e9: {
        Tuple *src = t->src;
        if (!IsRegister(src))
            return 0;
        Tuple *second = NextOf(src);
        if (!IsRegister(second))
            return 0;
        SsaRegister *reg = RegOf(second);
        if (RegOf(src)->number != reg->number)
            return 0;
        if (s == src || s == second)
            return 1;
        break;
    }
    }
    return 0;
}
