// Recognize a product of a wide operand and a constant in either order.
#include "lur.h"
#include "sym.h"

// Each classification reads the operand kind again.
static __forceinline unsigned char Read_kind(const volatile Tuple *t) { return t->kind; }

int __fastcall DisamParseMultTerms(Tuple *a, Tuple *b);

struct Inner3a { char pad_0[0x3a]; unsigned char constant : 1; };

static __forceinline bool isMultiplyOperand(Tuple *t)
{
    return (1u << Read_kind(t)) & 6;
}

static __forceinline bool hasMulValue(Tuple *t)
{
    return t->sym->sdsu.definition != 0;
}

static __forceinline bool isWideOperand(Tuple *t)
{
    return (1u << Read_kind(t)) & 0x180;
}

static __forceinline bool isConstOperand(Tuple *t)
{
    if (Read_kind(t) != 2)
        return false;
    tagSYM *inner = t->sym->field_c;
    return ((Inner3a *)inner)->constant != 0;
}

// @ 0x101b1930 forced 0,5,4,6,7/1,8,9,2,10,11,12,17,18,16,3,13,14,15~; frame align pad; counts entry=1000 fill; speed off
int __fastcall DisamParseMultiply(Tuple *t)
{
    Tuple *a = t->src;
    if (isMultiplyOperand(a) && hasMulValue(a))
        return 0;
    Tuple *b = a->next;
    if (isMultiplyOperand(b) && hasMulValue(b))
        return 0;
    if (isWideOperand(a) && isConstOperand(b) && DisamParseMultTerms(a, b))
        return 1;
    if (isWideOperand(b) && isConstOperand(a) && DisamParseMultTerms(b, a))
        return 1;
    return 0;
}
