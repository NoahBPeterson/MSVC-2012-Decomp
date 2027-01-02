// Approximate fixed-scale multiply and divide of two 64-bit operands.
#include "tuple.h"

extern int __fastcall PosOfHighBit(unsigned __int64 v);

// @ 0x10042440 forced 0,1,2,3,4,6,7,8,16,9,11,12,13,14,10,5,15; slot _b$1$8182 -4; slot _b$2$8183 12; slot _shift$1$8178 20
unsigned __int64 __fastcall ApproxMulDiv(unsigned __int64 a, unsigned __int64 b, unsigned __int64)
{
    if (!a || !b)
        return 0;
    if (a < b) {
        unsigned __int64 t = a;
        a = b;
        b = t;
    }
    unsigned int pa = PosOfHighBit(a);
    unsigned int pb = PosOfHighBit(b);
    unsigned int sum = pa + pb;
    if (sum <= 62)
        return (a * b) / 100000000u;
    unsigned int shift = (sum - 61) >> 1;
    if (shift > pb)
        return ~0ull;
    unsigned __int64 prod = (a >> shift) * (b >> shift);
    unsigned int n = shift + shift;
    while (n) {
        if ((prod >> 63) != 0)
            return ~0ull;
        prod += prod;
        --n;
    }
    return prod / 100000000u;
}
