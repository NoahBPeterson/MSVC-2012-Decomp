// Functions of lur.obj and lowerw.obj that share the compiler's thread state.
#include "lur.h"

// The thread-local block, as far as these functions reach into it.
struct TlsDccc {
    char pad_0[0xe4];
    int field_e4;                                  // 0xe4
};

struct LurTls {
    char pad_0[0xdccc];
    TlsDccc *field_dccc;                           // 0xdccc
    char pad_dcd0[0xdd08 - 0xdcd0];
    int field_dd08;                                // 0xdd08
    char pad_dd0c[0xef70 - 0xdd0c];
    int field_ef70;                                // 0xef70
    int field_ef74;                                // 0xef74
    Tuple *field_ef78;                             // 0xef78
    char pad_ef7c[0xef94 - 0xef7c];
    int field_ef94;                                // 0xef94
    char pad_ef98[0x1073c - 0xef98];
    int field_1073c;                               // 0x1073c
};
extern __declspec(thread) LurTls tls_0;

enum lurClassTag { LCT_None = 0 };

// The unroll record loop->lur points at.
struct UnrollRecord {
    int tag;                                       // 0x0
    int field_4;                                   // 0x4
    int field_8;                                   // 0x8
    int field_c;                                   // 0xc
    int field_10;                                  // 0x10
    int field_14;                                  // 0x14
};

void __fastcall LurHoistConverts(tagLOOP *loop);
Tuple *__fastcall LurFindInsertionPoint(tagLOOP *loop);
void __fastcall LurPreProcessDoWhile(tagLOOP *loop, tagBLOCK *block);
void __fastcall LurPreprocessFor(tagLOOP *loop, tagBLOCK *block, Tuple *tuple);
__int64 __fastcall LurPogoBasedTripCount(tagLOOP *loop, __int64 *p);
lurClassTag __fastcall LurClassifyLoop(tagLOOP *loop, __int64 *result);
void __fastcall LurInsertPrefetchs(tagLOOP *l, __int64 a, __int64 b, __int64 c);
int __fastcall LurClassifyDo(tagLOOP *loop, __int64 a, __int64 b, __int64 c);
int __fastcall LurClassifyWhile(tagLOOP *loop, __int64 a, __int64 b, __int64 c);
int __fastcall LurClassifyDoWhile(tagLOOP *loop, __int64 a, __int64 b, __int64 c);
int __fastcall LurClassifyReduction(tagLOOP *loop, __int64 a, __int64 b, __int64 c);
int __fastcall LurLoopIsOneIfIteration(tagLOOP *loop);
void __fastcall LurCollectModified(tagLOOP *loop);
void __fastcall LurCacheUnrollInfo(tagLOOP *loop, lurClassTag tag, int a, int b, __int64 c, __int64 d,
                                  __int64 e, int f, int g, int h);

// @ 0x100884b0 forced 0,1,12,2,3,4,10,11,5,6,7,30,31,32,33,34,15,16,17,18,9,19,20,21,8,13,14,35/22,23,24,25,26,27,28,29,36,37; lines docs/forced/100884b0.txt
int __fastcall LurClassifyNests(tagFUNC *func, tagLOOP *loop)
{
    int result = 0;
    Tuple *tuple;
    ++tls_0.field_ef70;
    for (; loop; loop = loop->next) {
        LurHoistConverts(loop);
        if (tls_0.field_dd08 != 0 && tls_0.field_ef94 != 0 && (loop->flags_4c & 2) == 0 && loop->nested != 0) {
            tls_0.field_ef78 = LurFindInsertionPoint(loop);
            if (tls_0.field_ef78 != 0 && (tls_0.field_dccc->field_e4 & 0x4a00000) == 0)
                LurPreProcessDoWhile(loop, loop->latch);
        } else if ((loop->flags_4c & 2) != 0 && (tls_0.field_dccc->field_e4 & 0x4a00000) == 0) {
            LurPreprocessFor(loop, loop->latch, tuple);
        }
        result |= LurClassifyNests(func, loop->nested);
        if (tls_0.field_dd08 != 0) {
            __int64 trip = 0;                      // named before iv, but cleared after it
            __int64 iv = 0;
            trip = 0;
            if (tls_0.field_1073c == 2) {
                trip = LurPogoBasedTripCount(loop, &iv);
                if (trip * iv < 100)
                    continue;
            }
            __int64 res;
            lurClassTag tag = LurClassifyLoop(loop, &res);
            LurInsertPrefetchs(loop, iv, trip, res);
            switch (tag) {
            case 1: {
                result |= LurClassifyDo(loop, trip, iv, res);
                UnrollRecord *lur = (UnrollRecord *)loop->lur;
                if (lur != 0 && LurLoopIsOneIfIteration(loop) != 0) {
                    lur->tag = 6;
                    result = 1;
                }
                break;
            }
            case 2:
                result |= LurClassifyWhile(loop, trip, iv, res);
                break;
            case 3:
                result |= LurClassifyDoWhile(loop, trip, iv, res);
                break;
            case 4:
                result |= LurClassifyReduction(loop, trip, iv, res);
                break;
            default:
                res = 0;
                LurCacheUnrollInfo(loop, tag, 0, 0, 0, trip, iv, 0, 0, 0);
                break;
            }
            UnrollRecord *lur = (UnrollRecord *)loop->lur;
            if (lur->field_10 != 0 || lur->field_8 != 0 || lur->field_14 != 0)
                LurCollectModified(loop);
        }
    }
    --tls_0.field_ef70;
    return result;
}
