// Register pressure driver (mdmiscw.obj).
#include "fleet/mdmiscw_wvm.h"

// One entry per block, shared with WvmRPComputeLocalLiveness and WvmRPComputeHighWaterMarks.
struct tagBLK_REGPRES_DATA {
    tagBV *liveIn, *liveOut;
    tagBV *use, *kill, *defined;
    tagBV *reachingIn, *reachingOut;
};
enum { RegPresPool = 0x1d };
struct PressureState {
    char field_8[0xdcf4 - 8];
    int field_dcf4;
};
typedef void (__fastcall *RpCallback)(tagBLOCK *, Tuple *, unsigned char);

extern __declspec(thread) PressureState tls_8;
void freemem(tagMEMPOOL pool);
void WvmRPComputeLocalLiveness(tagFUNC *f, tagBLK_REGPRES_DATA *buf);
unsigned char WvmRPComputeHighWaterMarks(tagFUNC *f, tagBLK_REGPRES_DATA *buf, RpCallback cb, unsigned char n);

// @ 0x101f6db0 forced conv ?WvmRPComputeHighWaterMarks@@YIEPAUtagFUNC@@PAUtagBLK_REGPRES_DATA@@P6IXPAUtagBLOCK@@PAVTuple@@E@ZE@Z dead=3
unsigned char WvmComputeRegisterPressure(tagFUNC *func, RpCallback cb, unsigned char n, int m)
{
    (void)m;
    PressureState *state = &tls_8;
    __assume(state != 0);
    if (!state->field_dcf4)
        return 0;
    tagFLOWGRAPH *graph = func->graph;
    unsigned count = graph->lastBlock->number - graph->firstBlock->number + 1;
    tagBLK_REGPRES_DATA *buf = (tagBLK_REGPRES_DATA *)getmem(RegPresPool, count * sizeof(*buf));
    WvmRPComputeLocalLiveness(func, buf);
    unsigned char result = WvmRPComputeHighWaterMarks(func, buf, cb, n);
    freemem((tagMEMPOOL)RegPresPool);
    return result;
}
