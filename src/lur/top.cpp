// build: ltcg
// Top-level loop unrolling pass (lur.obj).
#include <string.h>
#include "context.h"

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
    tlsContext.tls_ed68 = 0;
    if (tlsContext.profileMode == 2) {
        tlsContext.tls_ed68 = ((ProfileInfo *)g_103fa244.value)->count / 3;
        if (tlsContext.tls_ed68 > 1000000)
            tlsContext.tls_ed68 = 1000000;
    }
    tlsContext.tls_ef70 = 0;
    FgFindForwardPostDominators(func);
    SsaSetContainingBlocks(func);
    tagBV *bv = BvAllocPbv(MEMPOOL_LUR);
    bv->pool = MEMPOOL_LUR;
    tlsContext.tls_f2dc = bv;
    memset(tlsContext.tls_f0dc, 0, sizeof tlsContext.tls_f0dc);
    memset(tlsContext.ivRenames, 0, sizeof tlsContext.ivRenames);
    LurClearVisited(func);
    if (LurClassifyNests(func, func->loops)) {
        LurInitUnroll(func);
        LurUnrollNests(func, func->loops);
        LurEndUnroll(func, 0, 1);
        tlsContext.line = 0;
    } else {
        LurEndUnroll(func, 0, 0);
        SsaClearContainingBlocks(func);
    }
}
