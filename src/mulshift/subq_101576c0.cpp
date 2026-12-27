// @ 0x101576c0 forced 0,1,2,4,5,6,8,9,10,11,12,14,15,16,18,19,20,21,22,23,24,25,26,28,29,17,3/7,13,27
// The multiplier and shift that divide a signed 64-bit number by a constant
// (Hacker's Delight, figure 10-1), mulshift.obj.
#include "context.h"
struct smag64 {
    unsigned __int64 multiplier;
    int shift;
};
extern const smag64 g_10001750[];

static const unsigned __int64 TWO63 = 0x8000000000000000ui64;

smag64 *MsGetSignedMagic64(__int64 d)
{
    if ((unsigned __int64)(d - 3) <= 9)
        return (smag64 *)&g_10001750[d - 3];
    unsigned __int64 ad;
    if (d < 0)
        ad = -d;
    else
        ad = d;
    // The sign is taken from the low half, bit 31, as the original does; the book has d >> 63.
    unsigned __int64 t = TWO63 + ((unsigned)d >> 31);
    unsigned __int64 anc = t - 1 - t % ad;
    int p = 63;
    unsigned __int64 q1 = TWO63 / anc;
    unsigned __int64 r1 = TWO63 - q1 * anc;
    unsigned __int64 q2 = TWO63 / ad;
    unsigned __int64 r2 = TWO63 - q2 * ad;
    unsigned __int64 delta;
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
    (*(smag64 *)tlsContext.signedMagic64).multiplier = q2 + 1;
    if (d < 0)
        (*(smag64 *)tlsContext.signedMagic64).multiplier = -(*(smag64 *)tlsContext.signedMagic64).multiplier;
    (*(smag64 *)tlsContext.signedMagic64).shift = p - 64;
    return &(*(smag64 *)tlsContext.signedMagic64);
}
