// build: ltcg
// SzoResizeCmp (sizeopt.obj): a compare of leaves whose high bits are known is done in a smaller size.
#define TUPLETYPE_COPY __forceinline    // the copy is in line in rarely run code too
#include "context.h"
#include "symbol.h"
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;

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
    if (!sym->def)
        return -1;
    tagSYM *base = sym->base;
    tagSYM *q = (tagSYM *)base->def->dst;
    if (q->field_24_sym != base)
        return 0;
    return (unsigned char)base->field_38;
}

static __forceinline unsigned short SizeOf(Tuple *t) { return (unsigned short)t->type.Size(); }
// How many low bits of the leaf can be set.
static __forceinline int LowBits(Tuple *t)
{
    int zeros = SzoLeafHiZero(t);
    return (int)t->type.Size() * 8 - zeros;
}
static __forceinline int BothUnsignedFit(Tuple *leaf, int bits)
{
    Tuple *src = leaf->src;
    return LowBits(src) <= bits && LowBits(src->next) <= bits;
}
// The tests of the leaf's type are one condition around the rest, not early returns: their failures then share the last
// `return 0`, and that decides where the compiler saves ebx (only from the type test on).
// @ 0x10142bc0 forced 0,1,2,7,8,9,10,11,12,13,14,15,19,20,21,22,16,17,18,41,65,42,56,57,25,26,3,4,5,6,29,30,31,32,33,50,51,52,53,46,34,35,36,37,39,40,43,44,45,47,48,49,64~,23,24,54,55,38~,27,28,62,63,58,59,60,61,67,66/68,69,70,71,72,73,74,75,76,77; speed off; counts entry=1000 L2#1=1/0 L5#1=1/0 L12#3=1/0 L12#5=1/0 L12#7=1/0 L54#1=1/0 L20#5=1/9 fill; reg t687 ecx; reg t697 ecx; reg t712 ecx; reg _src$1#1 ebx; reg _src$1#3 ebx; reg _src$1#4 ebx; reg t733 eax
int __fastcall SzoResizeCmp(Tuple *instr, Tuple *t)
{
    if (tlsContext.managed)
        return 0;
    Tuple *leaf = t->sym->def;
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
            int spare = 8 - (int)leaf->type.Size();
            int n = spare * 8;
            Tuple *src = leaf->src;
            if (SzoBaseLeafHiZeros(src) >= n &&
                (SzoBaseLeafHiZeros(*(Tuple *volatile *)&src->next) >= n || (tlsContext.favorSpeed && KindOf(*(Tuple *volatile *)&src->next) == 7))) {
                SzoResizeInstr(leaf, 4);
                return 1;
            }
        }
    }
    return 0;
}
