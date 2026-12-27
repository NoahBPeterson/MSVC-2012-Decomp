// The vectoriser's worth-it gate.
#include "vect.h"
#include "context.h"

struct tagFUNC {
    char field_0[0xc];
    void *field_c;
};

// @ 0x101a2980 exact
bool __fastcall VectWorthIt(tagFUNC *func)
{
    if (tlsContext.profileMode == 1 || tlsContext.managed != 0)
        return false;
    return func->field_c != 0;
}
