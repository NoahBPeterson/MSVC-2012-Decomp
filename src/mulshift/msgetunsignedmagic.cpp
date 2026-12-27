// The multiplier, add flag and shift that divide an unsigned number by a constant (Hacker's Delight, figure 10-2).
#include "context.h"
struct umag {
    unsigned multiplier;
    int add;
    int shift;
};
extern const umag g_100017f0[];
// @ 0x10195390 forced 0,1,18,2,3,5,6,10,12,13,14,15,17,7,9,4,11,16/8
umag *MsGetUnsignedMagic(unsigned long d)
{
    if (d >= 3 && d <= 12)
        return (umag *)&g_100017f0[d - 3];
    (*(umag *)tlsContext.unsignedMagic).add = 0;
    unsigned long nc = 0xffffffff - (0 - d) % d;
    int p = 31;
    unsigned long q1 = 0x80000000 / nc;
    unsigned long r1 = 0x80000000 - q1 * nc;
    unsigned long q2 = 0x7fffffff / d;
    unsigned long r2 = 0x7fffffff - q2 * d;
    unsigned long delta;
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
            if (q2 >= 0x7fffffff)
                (*(umag *)tlsContext.unsignedMagic).add = 1;
            q2 = 2 * q2 + 1;
            r2 = 2 * r2 + 1 - d;
        } else {
            if (q2 >= 0x80000000)
                (*(umag *)tlsContext.unsignedMagic).add = 1;
            q2 = 2 * q2;
            r2 = 2 * r2 + 1;
        }
        delta = d - 1 - r2;
    } while (p < 64 && (q1 < delta || (q1 == delta && r1 == 0)));
    (*(umag *)tlsContext.unsignedMagic).multiplier = q2 + 1;
    (*(umag *)tlsContext.unsignedMagic).shift = p - 32;
    return &(*(umag *)tlsContext.unsignedMagic);
}
