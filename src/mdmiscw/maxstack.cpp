// build: /GS
// mdmiscw.obj: the deepest stack a managed function's evaluation needs.

#include <excpt.h>

struct _EXCEPTION_POINTERS;
int ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);

class Tuple;

extern __declspec(thread) int tls_12850;     // the stack level the search starts from
int WvmGetMaxStackLevelRecurse(Tuple *t, int level);

// The search itself is wrapped: an exception on the way ends it. The second parameter is not read.
// @ 0x100efe60 open 60% other: the filter and the handler are cold functions without names in the original, funclets of this function here; it also reserves 0x14 bytes of frame where this one reserves 8
int WvmGetMaxStackLevel(Tuple *t, int, int start)
{
    tls_12850 = start;
    __try {
        return WvmGetMaxStackLevelRecurse(t, 0);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0;
    }
}
