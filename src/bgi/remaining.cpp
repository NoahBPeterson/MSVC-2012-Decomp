// Remaining buffer-overflow instrumentation helpers.
#include "fleet/bgi_s029.h"

// WrapFunctionCall (0x101c9780) is in bgi/wrap_call.cpp.

// CreateGuardSymbol (0x101c6ae0) is in bgi/guard.cpp.

// @ 0x101c5c50 open
void __fastcall ChangeSymbolAlignment(tagSYMBOL *sym, unsigned align)
{
    if (align <= *(unsigned *)((char *)sym + 0x48))
        return;
    *(unsigned *)((char *)sym + 0x48) = align;
    SetStackAlignment((tagFUNC *)sym->field_10);
}
