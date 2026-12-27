// build: ltcg
// Top-level loop unrolling pass (lur.obj).
#include <string.h>

struct tagLOOP;
struct tagBV {
    char field_0[4];
    unsigned char pool;             // 0x04
};

struct tagFUNC {
    char field_0[0xc];
    tagLOOP *loops;                 // 0x0c
};

struct ProfileInfo {
    char field_0[0x48];
    __int64 count;                  // 0x48
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
struct ProfileSummary;
extern AccessControlled<ProfileSummary *, ValidateNoWorkerWrite> g_103fa244;

// In this file's own link the thread state starts at +0x90.
struct ThreadState {
    char field_90[0xdcbc - 0x90];
    int field_dcbc;                 // 0xdcbc
    char field_dcc0[0xed68 - 0xdcc0];
    __int64 hotCount;               // 0xed68  (a third of the profile's count, at most a million)
    int field_ed70[0x80];           // 0xed70
    int field_ef70;                 // 0xef70
    char field_ef74[0xf0dc - 0xef74];
    unsigned char field_f0dc[0x100];
    unsigned char field_f1dc[0x100];
    tagBV *field_f2dc;              // 0xf2dc
    char field_f2e0[0x1073c - 0xf2e0];
    int profileMode;                // 0x1073c
};
extern __declspec(thread) ThreadState tls_90;

enum tagMEMPOOL { MEMPOOL_LUR = 0x16 };

void FgFindForwardPostDominators(tagFUNC *func);
void SsaSetContainingBlocks(tagFUNC *func);
void SsaClearContainingBlocks(tagFUNC *func);
void LurClearVisited(tagFUNC *func);
int LurClassifyNests(tagFUNC *func, tagLOOP *loop);
void LurInitUnroll(tagFUNC *func);
int LurUnrollNests(tagFUNC *func, tagLOOP *loop);
tagBV *BvAllocPbv(tagMEMPOOL pool);

// A stand-in for the body in lur_end_unroll.cpp: the whole-program link knows that the second argument is not read, so the
// call below loads nothing for it.
void EndUnroll(tagFUNC *func, int);
__declspec(noinline) void LurEndUnroll(tagFUNC *func, int, int unrolled)
{
    EndUnroll(func, unrolled);
    if (unrolled)
        EndUnroll(func, 0);
}

// @ 0x100866b0 forced 0,5,7,6,8/1,2,3,4; frame align pad+callee
void LurUnroll(tagFUNC *func)
{
    tls_90.hotCount = 0;
    if (tls_90.profileMode == 2) {
        tls_90.hotCount = ((ProfileInfo *)g_103fa244.value)->count / 3;
        if (tls_90.hotCount > 1000000)
            tls_90.hotCount = 1000000;
    }
    tls_90.field_ef70 = 0;
    FgFindForwardPostDominators(func);
    SsaSetContainingBlocks(func);
    tagBV *bv = BvAllocPbv(MEMPOOL_LUR);
    bv->pool = MEMPOOL_LUR;
    tls_90.field_f2dc = bv;
    memset(tls_90.field_f0dc, 0, sizeof tls_90.field_f0dc);
    memset(tls_90.field_f1dc, 0, sizeof tls_90.field_f1dc);
    LurClearVisited(func);
    if (LurClassifyNests(func, func->loops)) {
        LurInitUnroll(func);
        LurUnrollNests(func, func->loops);
        LurEndUnroll(func, 0, 1);
        tls_90.field_dcbc = 0;
    } else {
        LurEndUnroll(func, 0, 0);
        SsaClearContainingBlocks(func);
    }
}
