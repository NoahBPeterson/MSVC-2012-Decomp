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

// @ 0x101a0240 forced 0,3,4,6,7,8,2,11,16,17,18,12,13,14,1,9,10,5,15,19,29,21,22,27,28,30,20/23,24,25,26; counts entry=1000 fill bi@49.0=0:0:0; speed off
int __fastcall LurDetermineReductionUnrollAmount(tagLOOP *loop, __int64 a, __int64 b,
                                                 int *out1, int *out2, int *out3, int *out4)
{
    int c1, cOut, c2, c3, c4, c5;
    int c6, c7, c8, c9, c10, c11;
    ReductionLur *lur = (ReductionLur *)loop->lur;

    if (!LurCountTuples(loop, &cOut, &c1, &c2, &c3, &c4, &c5, &c6, &c7, &c8, &c9, &c10, &c11)) {
        lur->field_0 = 0x13;
        return 0;
    }

    int tuples = cOut, defs = c1;
    *out2 = tuples;
    *out1 = defs;
    *out3 = c6;
    if (defs > 1 && c6 == 0)
        return 0;
    *out4 = 0;

    if (b != 0) {
        int full = LurCompletelyUnroll(loop, b);
        if (full) {
            *out4 = full;
            return full;
        }
    }

    if (tuples > 0x18)
        return 0;

    if (defs < 0x10 && b > 1) {
        int cand = tuples >= 0x1c ? (tuples < 0x38 ? 3 : 2) : 4;
        for (; cand >= 2; --cand) {
            if (b % cand == 0)
                return cand;
        }
    }

    lur->field_0 = 0x1b;
    return tls_1073c == 2 && a < 2 ? 0 : 2;
}
