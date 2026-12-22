// Pick the unroll amount for a reduction loop (lur.obj).
#include "lur.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_1073c;

struct ReductionLur {
    int field_0;                                     // 0x0
};

int __fastcall LurCountTuples(tagLOOP *loop, int *out, int *p1, int *p2, int *p3, int *p4,
                              int *p5, int *p6, int *p7, int *p8, int *p9, int *p10, int *p11);
int __fastcall LurCompletelyUnroll(tagLOOP *loop, __int64 n);
extern "C" __int64 __fastcall allrem(__int64 a, __int64 b);

// @ 0x101a0240 open 87% layout: the CountTuples statistics, complete-unroll call and divisor search are reproduced, but the profiled build swaps the first two count locals, pushes edi only after the count call, and moves the tls/a>=2 fallback to a cold area
int __fastcall LurDetermineReductionUnrollAmount(tagLOOP *loop, __int64 a, __int64 b,
                                                 int *out1, int *out2, int *out3, int *out4)
{
    int cOut, c1, c2, c3, c4, c5;
    int c6, c7, c8, c9, c10, c11;
    ReductionLur *lur = (ReductionLur *)loop->lur;

    if (!LurCountTuples(loop, &cOut, &c1, &c2, &c3, &c4, &c5, &c6, &c7, &c8, &c9, &c10, &c11)) {
        lur->field_0 = 0x13;
        return 0;
    }

    *out2 = cOut;
    *out1 = c1;
    *out3 = c6;
    if (c1 > 1 && c6 == 0)
        return 0;
    *out4 = 0;

    if (b != 0) {
        int full = LurCompletelyUnroll(loop, b);
        if (full) {
            *out4 = full;
            return full;
        }
    }

    if (cOut > 0x18)
        return 0;

    if (c1 < 0x10 && b > 1) {
        int cand = cOut >= 0x1c ? (cOut < 0x38 ? 3 : 2) : 4;
        for (;;) {
            if (cand < 2)
                break;
            if (allrem(b, cand) == 0)
                return cand;
            --cand;
        }
    }

    lur->field_0 = 0x1b;
    if (tls_1073c == 2)
        return a >= 2 ? 2 : 0;
    return 2;
}
