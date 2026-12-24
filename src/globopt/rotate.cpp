// build: ltcg /O1 /Ob1
// Folding a rotate intrinsic whose operands are constants.
#include <stdlib.h>
#pragma intrinsic(_rotl, _rotr)

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple;
struct tagSYM {
    char pad_0[0xc];
    tagSYM *root;                // 0xc, the symbol that holds all of the overlapping ones
    tagSYM *nextEquiv;           // 0x10
    char pad_14[4];
    Tuple *def;                  // 0x18
    char pad_1c[8];
    unsigned long size;          // 0x24
    long offset;                 // 0x28
};
enum tagMEMPOOL { MP_0 = 0 };
#pragma pack(push, 4)
class Tuple {
public:
    char pad_0[4];
    Tuple *next;                 // 0x4
    unsigned opcode;             // 0x8
    unsigned char kind;          // 0xc
    char pad_d[3];
    TupleType type;              // 0x10
    char pad_14[0x10];
    tagSYM *sym;                 // 0x24
    __int64 value;               // 0x28
    Tuple *src;                  // 0x30
    Tuple *dst;                  // 0x34
    char pad_38[0x10];
    unsigned short intrinNum;    // 0x48

    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static Tuple *__fastcall MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                                       void(__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall UnlinkDst(Tuple *t, Tuple *dst);
    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static void __fastcall InsertAfter(Tuple *t, Tuple *where);
};
#pragma pack(pop)

// Records the definition for a symbol and everything that overlaps it. src/sym/setdef.cpp has the function itself; its
// body stands here because the caller keeps the copy in edx across the call, which the compiler only does when it
// knows that the callee leaves edx alone.
__declspec(noinline) void SymSetSyDef(tagSYM *sym, Tuple *def)
{
    for (tagSYM *s = sym->root; s; s = s->nextEquiv)
        if (s == sym || (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset))
            s->def = def;
}

// Testing the halves separately keeps the two compares of the original in place of one `or`.
static __forceinline bool IsZero(__int64 value)
{
    return (unsigned)value == 0 && (unsigned)((unsigned __int64)value >> 32) == 0;
}

// The same for a value in memory: by reference it is not copied first.
static __forceinline bool IsZeroField(const __int64 &value)
{
    const unsigned *halves = (const unsigned *)&value;
    return halves[0] == 0 && halves[1] == 0;
}

// The mask in a local, returned by value, keeps the full-width `and eax, 6` of the original (docs/codegen.md);
// the expression in place lets the compiler narrow the test.
static __forceinline int SymKindMask(unsigned kind)
{
    int mask = (1u << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// The constants stand behind the two operands' definitions. 0x9f and 0xa0 rotate 32 bits left and right, 0x32d and
// 0x32e 64 bits, 0x5f5 and 0x5f7 a byte right and left, 0x5f6 and 0x5f8 a word. A rotate by 0 is a copy whatever
// the value is.
// @ 0x101adad0 forced 0,1,4,5,6,13,14,15,16,17,22,18,19,20,21,33,2,3,26,27,28,29,30,7,8,9,10,11,12,25/37,38,39,40,41,42,43,44,45,46,47,31,32,48,49,50,34,23,24,36,35; speed off; counts entry=10000000 fill L5#1=2000000/8000000 L6#1=3000000/5000000 L52#1=1000000/1000000 v@1=2:1000000,4:1000000,6:1500000,14:1500000; reg operand$1#1 esi; prio dst$1 2; prio result$1 7; reg t$1 eax; reg amount$1 ecx; frame align pad
Tuple *__fastcall GoptFoldRotate(Tuple *t)
{
    Tuple *operand = t->src->sym->def->src;
    Tuple *amount = t->src->next->sym->def->src;
    Tuple *result;
    if (operand->kind == 7) {
        if (amount->kind != 7)
            return 0;
        __int64 value = operand->value;
        __int64 count = amount->value;
        switch (t->intrinNum) {
        case 0x9f:
            value = (unsigned)_rotl((unsigned)value, (int)count);
            break;
        case 0xa0:
            value = (unsigned)_rotr((unsigned)value, (int)count);
            break;
        case 0x32d:
            count &= 63;
            if (!IsZero(count))
                value = (value << (int)count) | ((unsigned __int64)value >> (int)(64 - count));
            break;
        case 0x32e:
            count &= 63;
            if (!IsZero(count))
                value = ((unsigned __int64)value >> (int)count) | (value << (int)(64 - count));
            break;
        case 0x5f5:
            count &= 7;
            if (!IsZero(count))
                value = ((unsigned char)value >> (int)count) | ((unsigned char)value << (int)(8 - count));
            break;
        case 0x5f6:
            count &= 15;
            if (!IsZero(count))
                value = ((unsigned short)value >> (int)count) | ((unsigned short)value << (int)(16 - count));
            break;
        case 0x5f7:
            count &= 7;
            if (!IsZero(count))
                value = ((unsigned char)value << (int)count) | ((unsigned char)value >> (int)(8 - count));
            break;
        case 0x5f8:
            count &= 15;
            if (!IsZero(count))
                value = ((unsigned short)value << (int)count) | ((unsigned short)value >> (int)(16 - count));
            break;
        default:
            __assume(0);
        }
        result = Tuple::MakeIntConst(t->type, value);
    } else {
        if (amount->kind != 7 || !IsZeroField(amount->value))
            return 0;
        result = Tuple::Copy(operand, MP_0);
    }
    Tuple *dst = t->dst;
    Tuple::UnlinkDst(t, dst);
    Tuple *copy = Tuple::MakeUnary(0x510, t->type, dst, result, Tuple::InsertAfter, t);
    if (SymKindMask(dst->kind) && dst->sym->def) {
        if (dst->sym->root->nextEquiv)
            SymSetSyDef(dst->sym, copy);
        else
            dst->sym->def = copy;
    }
    return copy;
}
