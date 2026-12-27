// FCOMSymbol of the read/write COFF symbol (utccom.obj): not implemented.
// build: /GS
#include <excpt.h>
#include "utccom.h"

struct _EXCEPTION_POINTERS;
int __fastcall ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);

// The original has the frame of a __try, but its scope table names no filter and no handler: the __try itself was
// removed because nothing reaches it. What stood inside it is not known.
// @ 0x10224520 exact
long CCOFFSym::XCOFFSymRW::FCOMSymbol(int *)
{
    return 0x80004001;

    __try {
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}
