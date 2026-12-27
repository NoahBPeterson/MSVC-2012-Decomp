// Making a new PAS value for a direct PAS number.
#include "internal.h"
#include "context.h"

unsigned ItfNewPASAux(unsigned counter, long a, unsigned b, unsigned c, unsigned d, unsigned e);

// @ 0x10199e60 exact
unsigned __fastcall ItfPureNewValuePas(unsigned a, unsigned b)
{
    unsigned n = ++tlsContext.lastValue;
    return ItfNewPASAux(n, 0, b, a, a, n);
}
