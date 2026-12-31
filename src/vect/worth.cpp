// The vectoriser's worth-it gate.
#include "func.h"
#include "vect.h"
#include "context.h"


// @ 0x101a2980 exact
bool __fastcall VectWorthIt(tagFUNC *func)
{
    if (tlsContext.profileMode == 1 || tlsContext.managed != 0)
        return false;
    return func->loops != 0;
}
