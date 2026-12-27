// Register pressure driver (mdmiscw.obj).
#include "fleet/mdmiscw_wvm.h"
#include "context.h"

// One entry per block, shared with WvmRPComputeLocalLiveness and WvmRPComputeHighWaterMarks.
struct tagBLK_REGPRES_DATA {
    tagBV *liveIn, *liveOut;
    tagBV *use, *kill, *defined;
    tagBV *reachingIn, *reachingOut;
};
enum { RegPresPool = 0x1d };
typedef void (__fastcall *RpCallback)(tagBLOCK *, Tuple *, unsigned char);

void freemem(tagMEMPOOL pool);
void WvmRPComputeLocalLiveness(tagFUNC *f, tagBLK_REGPRES_DATA *buf);
unsigned char WvmRPComputeHighWaterMarks(tagFUNC *f, tagBLK_REGPRES_DATA *buf, RpCallback cb, unsigned char n);

// @ 0x101f6db0 forced conv ?WvmRPComputeHighWaterMarks@@YIEPAUtagFUNC@@PAUtagBLK_REGPRES_DATA@@P6IXPAUtagBLOCK@@PAVTuple@@E@ZE@Z dead=3
unsigned char WvmComputeRegisterPressure(tagFUNC *func, RpCallback cb, unsigned char n, int m)
{
    (void)m;
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (!state->optimizing)
        return 0;
    tagFLOWGRAPH *graph = func->graph;
    unsigned count = graph->lastBlock->number - graph->firstBlock->number + 1;
    tagBLK_REGPRES_DATA *buf = (tagBLK_REGPRES_DATA *)getmem(RegPresPool, count * sizeof(*buf));
    WvmRPComputeLocalLiveness(func, buf);
    unsigned char result = WvmRPComputeHighWaterMarks(func, buf, cb, n);
    freemem((tagMEMPOOL)RegPresPool);
    return result;
}
