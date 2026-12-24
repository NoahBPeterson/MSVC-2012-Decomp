// build: ltcg
// SzoResizeCmp (sizeopt.obj): a compare of leaves whose high bits are known is done in a smaller size.
struct tagSYM;
struct tagBLOCK;

class TupleType {
public:
    unsigned bits;                                              // 0x10 in Tuple
    __forceinline unsigned size32() const { return (unsigned short)bits & 0xfff; }
};

class Tuple {
public:
    void *vtable;                                               // 0x00
    Tuple *next;                                                // 0x04
    int opcode;                                                 // 0x08
    unsigned char kind;                                         // 0x0c
    unsigned char flags;                                        // 0x0d
    unsigned char field_e;                                      // 0x0e
    unsigned char condition;                                    // 0x0f
    TupleType type;                                             // 0x10
    union { unsigned field_14; struct { unsigned ssaKind : 2; unsigned defNo : 30; }; }; // 0x14
    union { Tuple *prev; Tuple *field_18; };                     // 0x18
    tagBLOCK *block;                                            // 0x1c
    unsigned short line;                                        // 0x20
    unsigned short field_22;                                    // 0x22
    union { int field_24; tagSYM *sym; };                        // 0x24
    int field_28;                                               // 0x28
    int field_2c;                                               // 0x2c
    Tuple *src;                                                 // 0x30
    Tuple *dst;                                                 // 0x34
    int field_38;                                               // 0x38
    int field_3c;                                               // 0x3c
    int field_40;                                               // 0x40
    int field_44;                                               // 0x44
};

struct tagSYM {
    int field_0;                                                // 0x00
    int field_4;                                                // 0x04
    unsigned char kind;                                         // 0x08
    unsigned char field_9;                                      // 0x09
    unsigned char field_a;                                      // 0x0a
    unsigned char field_b;                                      // 0x0b
    tagSYM *field_c;                                            // 0x0c
    int field_10;                                               // 0x10
    int field_14;                                               // 0x14
    Tuple *field_18;                                            // 0x18
    int field_1c;                                               // 0x1c
    unsigned field_20;                                          // 0x20
    int field_24;                                               // 0x24
    int field_28;                                               // 0x28
    int field_2c;                                               // 0x2c
    int field_30;                                               // 0x30
    int field_34;                                               // 0x34
    int field_38;                                               // 0x38
    int field_3c;                                               // 0x3c
    int field_40;                                               // 0x40
    int field_44;                                               // 0x44
};

// The thread's state; members are named after their offsets in it. The link of this file puts the variable at 0x70.
struct ThreadState {
    char pad_0[0xdd08 - 0x70];
    int field_dd08;                                             // 0xdd08
    char pad_dd0c[0x123f4 - 0xdd0c];
    int field_123f4;                                            // 0x123f4
};
extern __declspec(thread) ThreadState tls_70;

extern int __fastcall SzoLeafHiZero(Tuple *t);
extern int __fastcall SzoLeafHiSignExtensionOfLo8(Tuple *t);
extern int __fastcall SzoLeafHiSignExtensionOfLo16(Tuple *t);
extern int __fastcall SzoLeafHiSignExtensionOfLo32(Tuple *t);
extern int __fastcall SzoUnsignedCC(Tuple *t);
extern int __fastcall SmdResizeWorthIt(Tuple *t, int n);
extern void __fastcall SzoResizeInstr(Tuple *t, int n);

// The assertion on the value has the kind read into a register before the test.
static __forceinline unsigned KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind < 128);
    return kind;
}
// SzoBaseLeafHiZeros (sizeopt/hizero_t170.cpp, 0x10141ec0): the caller relies on its leaving edx alone.
__declspec(noinline) int __fastcall SzoBaseLeafHiZeros(Tuple *t)
{
    unsigned char kind = t->kind;
    if ((unsigned char)(kind - 1) > 1)
        return 0;
    tagSYM *sym = t->sym;
    if (!sym->field_18)
        return -1;
    tagSYM *base = sym->field_c;
    tagSYM *q = (tagSYM *)base->field_18->dst;
    if (q->field_24 != (int)base)
        return 0;
    return (unsigned char)base->field_38;
}

static __forceinline unsigned short SizeOf(Tuple *t) { return (unsigned short)t->type.size32(); }
// How many low bits of the leaf can be set.
static __forceinline int LowBits(Tuple *t)
{
    int zeros = SzoLeafHiZero(t);
    return (int)t->type.size32() * 8 - zeros;
}
static __forceinline int BothUnsignedFit(Tuple *leaf, int bits)
{
    Tuple *src = leaf->src;
    return LowBits(src) <= bits && LowBits(src->next) <= bits;
}
// The tests of the leaf's type are one condition around the rest, not early returns: their failures then share the last
// `return 0`, and that decides where the compiler saves ebx (only from the type test on).
// @ 0x10142bc0 forced 0,1,2,7,8,9,10,11,12,13,14,15,19,20,21,22,16,17,18,41,65,42,56,57,25,26,3,4,5,6,29,30,31,32,33,50,51,52,53,46,34,35,36,37,39,40,43,44,45,47,48,49,64~,23,24,54,55,38~,27,28,62,63,58,59,60,61,67,66/68,69,70,71,72,73,74,75,76,77; speed off; counts entry=1000 L2#1=1/0 L5#1=1/0 L12#3=1/0 L12#5=1/0 L12#7=1/0 L54#1=1/0 L20#5=1/9 fill; reg t655 ecx; reg t665 ecx; reg t680 ecx; reg _src$1#1 ebx; reg _src$1#3 ebx; reg _src$1#4 ebx; reg t701 eax
int __fastcall SzoResizeCmp(Tuple *instr, Tuple *t)
{
    if (tls_70.field_123f4)
        return 0;
    Tuple *leaf = ((tagSYM *)t->field_24)->field_18;
    if (leaf->opcode != 0x53d)
        return 0;
    unsigned base = (leaf->type.bits >> 12) & 0x1f;
    if (base != 5 && base != 0xf &&
        !((base == 0xc && SizeOf(leaf) <= 0x10) || (base == 0xd && SizeOf(leaf) <= 0x10) ||
          (base == 0xe && SizeOf(leaf) <= 0x10)) &&
        SizeOf(leaf) <= 8 &&
        (!leaf->src || (SizeOf(leaf->src) <= 8 && (leaf->src->type.bits & 0x1f000) != 0x5000))) {
        if (SizeOf(leaf) > 1) {
            if (BothUnsignedFit(leaf, 8) && SzoUnsignedCC(instr) && SmdResizeWorthIt(leaf, 1)) {
                SzoResizeInstr(leaf, 1);
                return 1;
            }
            if ((SzoLeafHiSignExtensionOfLo8(leaf->src) || LowBits(leaf->src) <= 7) &&
                (SzoLeafHiSignExtensionOfLo8(leaf->src->next) || LowBits(leaf->src->next) <= 7) &&
                SmdResizeWorthIt(leaf, 1)) {
                SzoResizeInstr(leaf, 1);
                return 1;
            }
        }
        if (SizeOf(leaf) > 2) {
            if (BothUnsignedFit(leaf, 16) && SzoUnsignedCC(instr) && SmdResizeWorthIt(leaf, 2)) {
                SzoResizeInstr(leaf, 2);
                return 1;
            }
            if ((SzoLeafHiSignExtensionOfLo16(leaf->src) || LowBits(leaf->src) <= 15) &&
                (SzoLeafHiSignExtensionOfLo16(leaf->src->next) || LowBits(leaf->src->next) <= 15) &&
                SmdResizeWorthIt(leaf, 2)) {
                SzoResizeInstr(leaf, 2);
                return 1;
            }
        }
        if (SizeOf(leaf) > 4) {
            if (BothUnsignedFit(leaf, 32) && SzoUnsignedCC(instr) && SmdResizeWorthIt(leaf, 4)) {
                SzoResizeInstr(leaf, 4);
                return 1;
            }
            if ((SzoLeafHiSignExtensionOfLo32(leaf->src) || LowBits(leaf->src) <= 31) &&
                (SzoLeafHiSignExtensionOfLo32(leaf->src->next) || LowBits(leaf->src->next) <= 31) &&
                SmdResizeWorthIt(leaf, 4)) {
                SzoResizeInstr(leaf, 4);
                return 1;
            }
        }
        if (SizeOf(leaf) == 2 && (leaf->type.bits & 0x1f000) == 0x2000) {
            int spare = 8 - (int)leaf->type.size32();
            int n = spare * 8;
            Tuple *src = leaf->src;
            if (SzoBaseLeafHiZeros(src) >= n &&
                (SzoBaseLeafHiZeros(*(Tuple *volatile *)&src->next) >= n || (tls_70.field_dd08 && KindOf(*(Tuple *volatile *)&src->next) == 7))) {
                SzoResizeInstr(leaf, 4);
                return 1;
            }
        }
    }
    return 0;
}
