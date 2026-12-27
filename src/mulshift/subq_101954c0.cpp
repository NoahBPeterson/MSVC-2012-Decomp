// The multiplier, add flag and shift that divide an unsigned 64-bit number by a constant (Hacker's Delight, figure 10-2).
#include "context.h"
struct umag64 {
    unsigned __int64 multiplier;
    int add;
    int shift;
};
extern const umag64 g_100016b0[];
// @ 0x101954c0 forced 0,1,2,4,5,6,7,9,10,11,12,18,19,20,22,23,24,25,26,27,28,30,31,13,14,15,17,8,3,21,16/29
umag64 *MsGetUnsignedMagic64(unsigned __int64 d)
{
    if (d >= 3 && d <= 12)
        return (umag64 *)&g_100016b0[d - 3];
    (*(umag64 *)tlsContext.unsignedMagic64).add = 0;
    unsigned __int64 nc = 0xffffffffffffffff - (0 - d) % d;
    int p = 63;
    unsigned __int64 q1 = 0x8000000000000000 / nc;
    unsigned __int64 r1 = 0x8000000000000000 - q1 * nc;
    unsigned __int64 q2 = 0x7fffffffffffffff / d;
    unsigned __int64 r2 = 0x7fffffffffffffff - q2 * d;
    unsigned __int64 delta;
    do {
        p++;
        if (r1 >= nc - r1) {
            q1 = 2 * q1 + 1;
            r1 = 2 * r1 - nc;
        } else {
            q1 = 2 * q1;
            r1 = 2 * r1;
        }
        if (r2 + 1 >= d - r2) {
            if (q2 >= 0x7fffffffffffffff)
                (*(umag64 *)tlsContext.unsignedMagic64).add = 1;
            q2 = 2 * q2 + 1;
            r2 = 2 * r2 + 1 - d;
        } else {
            if (q2 >= 0x8000000000000000)
                (*(umag64 *)tlsContext.unsignedMagic64).add = 1;
            q2 = 2 * q2;
            r2 = 2 * r2 + 1;
        }
        delta = d - 1 - r2;
    } while (p < 128 && (q1 < delta || (q1 == delta && r1 == 0)));
    (*(umag64 *)tlsContext.unsignedMagic64).multiplier = q2 + 1;
    (*(umag64 *)tlsContext.unsignedMagic64).shift = p - 64;
    return &(*(umag64 *)tlsContext.unsignedMagic64);
}
