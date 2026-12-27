// Making a new value of a PAS.
#include "internal.h"
#include "context.h"

struct PasWord {                                        // the map table is walked in 8-byte words, two to an entry
    unsigned lo;
    unsigned hi;
};

unsigned ItfNewPASAux(unsigned counter, long a, unsigned b, unsigned c, unsigned d, unsigned e);

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x10172510 forced reg _pas$2 ecx; reg t222 esi
unsigned ItfNewValuePas(unsigned pas)
{
    unsigned first = tlsContext.tls_ec48;
    unsigned result = pas;
    if (pas >= first) {
        pas -= first;
        ++tlsContext.lastValue;
        _ReadWriteBarrier(); // Increment the counter before reading the map pointer.
        pas += pas;
        result = ItfNewPASAux(tlsContext.lastValue, ((PasWord *&)tlsContext.pasMap)[pas + 1].hi, ((PasWord *&)tlsContext.pasMap)[pas + 1].lo, ((PasWord *&)tlsContext.pasMap)[pas].lo, result,
                            ((PasWord *&)tlsContext.pasMap)[pas].hi);
    }
    return result;
}

// @ 0x10050e60 exact
unsigned ItfGetRealIndex(unsigned pas)
{
    unsigned start = tlsContext.tls_ec48;
    if (pas < start)
        return pas;
    unsigned slot = pas - start;
    slot += slot;
    return ((PasWord *&)tlsContext.pasMap)[slot].lo;
}
