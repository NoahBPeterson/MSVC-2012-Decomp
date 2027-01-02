// Profile-guided loop unrolling: scaling a fixed-trip-count loop.
// build: /Oy
#include "pogolur.h"
#include "context.h"

// @ 0x10213640 forced frame align pad; reg _inner$1 eax
void __fastcall PogoLurUnrollFixed(tagLOOP *loop, int count, Tuple *unused)
{
    PogoInner1c *inner = ((PogoInner14 *)loop->head)->inner1c;
    if (count) {
        // Keep the tuple value in a register until the store, then reread the pointer from TLS.
        __int64 *value = (__int64 *)inner->tuple->field_38;
        __assume(value != 0);
        tlsContext.scaleCount = value;
        __int64 *volatile &slot = tlsContext.scaleCount;
        *slot /= count;
        PogoPlaceLoopScaleProbes(loop);
    } else {
        PogoLurUpdateLoopBranch(inner->tuple);
        tlsContext.scaleCount = 0;
    }
}
