// Scanning the instruction list after outlining.
#include "tuple.h"

struct tagFUNC;

int __fastcall OtlScanTuplist(tagFUNC *func, tagFUNC *func2, Tuple *list, unsigned long flags, int extra);

// @ 0x101df600 forced frame align on
int __fastcall OtlScanTuplist(tagFUNC *func, tagFUNC *func2, Tuple *list, unsigned long flags)
{
    return OtlScanTuplist(func, func2, list, flags, 0);
}
