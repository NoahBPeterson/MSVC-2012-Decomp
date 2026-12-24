// The tuple counts set the unroll factor and give the caller its loop statistics.
#include "lur.h"

extern __declspec(thread) int tls_1073c;
int __fastcall LurCountTuples(tagLOOP *, int *, int *, int *, int *, int *, int *,
                             int *, int *, int *, int *, int *, int *);

// A failed count writes a reason in the first word of the loop's unrolling data.
struct UnrollStatus {
    int reason;
};

// @ 0x101a5120 forced 0,4,6,30,33,34,35,37,38,36,1,3,31,32,5,2/7,8,9,10,11,12,13,15,16,17,19,20,21,22,24,25,26,27,28,29,14,18,23; reg count ebx
int __fastcall LurDetermineWhileUnrollAmount(tagLOOP *loop, __int64 limit, int *out1, int *out2, int *out3)
{
    int count, c1, c2, c3, c4, c5, c6, c7, c8, c9, c10, c11;
    if (!LurCountTuples(loop, &count, &c1, &c2, &c3, &c4, &c5, &c6, &c7, &c8, &c9, &c10, &c11)) {
        if (loop->lur)
            ((UnrollStatus *)loop->lur)->reason = 11;
        return 0;
    }

    *out2 = count;
    *out3 = c6;
    *out1 = c1;
    if (count > 96)
        return 0;

    int factor = 2;
    if (tls_1073c == factor) {
        if (limit > 64) {
            if (c6 > 0) {
                if (limit > 1000)
                    return 16;
                if (limit > 500)
                    return 8;
            }
            for (int d = 6; d > factor; --d)
                if (limit % d == 0)
                    return d;
        }
        if (count >= 12 && limit <= 200)
            factor = 2;
        else
            factor = 4;
        return factor;
    }

    if (c6 > 0 && !c11)
        return count < 24 ? 8 : 4;
    if (count < 12)
        return 4;
    return c11 ? 0 : factor;
}
