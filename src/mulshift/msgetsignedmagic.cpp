// The multiplier and shift that divide a signed number by a constant (Hacker's Delight, figure 10-1).
#include "context.h"
struct smag {
    int multiplier;
    int shift;
};
extern const smag g_10001868[];
// @ 0x10157580 forced 0,3,5,6,8,10,11,13,15,16,9,1,2,4,14,7,12
smag *MsGetSignedMagic(long d)
{
    if ((unsigned long)d < 13 && d >= 3)
        return (smag *)&g_10001868[d - 3];
    unsigned long ad = d;
    if (d < 0)
        ad = -d;
    unsigned long t = 0x80000000 + ((unsigned long)d >> 31);
    unsigned long anc = t - 1 - t % ad;
    int p = 31;
    unsigned long q1 = 0x80000000 / anc;
    unsigned long r1 = 0x80000000 - q1 * anc;
    unsigned long q2 = 0x80000000 / ad;
    unsigned long r2 = 0x80000000 - q2 * ad;
    unsigned long delta;
    do {
        p++;
        q1 *= 2;
        r1 *= 2;
        if (r1 >= anc) {
            q1++;
            r1 -= anc;
        }
        q2 *= 2;
        r2 *= 2;
        if (r2 >= ad) {
            q2++;
            r2 -= ad;
        }
        delta = ad - r2;
    } while (q1 < delta || (q1 == delta && r1 == 0));
    (*(smag *)tlsContext.signedMagic).multiplier = q2 + 1;
    if (d < 0)
        (*(smag *)tlsContext.signedMagic).multiplier = -(*(smag *)tlsContext.signedMagic).multiplier;
    (*(smag *)tlsContext.signedMagic).shift = p - 32;
    return &(*(smag *)tlsContext.signedMagic);
}
