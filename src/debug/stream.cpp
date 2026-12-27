// Debug output stream setup.
#include <intrin.h>
#include "context.h"

extern "C" __declspec(dllimport) void *__cdecl __iob_func(void);
int __fastcall dboutputToDbOutputStream(unsigned short const *s);

// The public name says cdecl (YA), but the code passes the argument in ecx and restores it.
// @ 0x101c06d0 forced frame align pad
int __fastcall sub_101c06d0(unsigned short const *s)
{
    if (!((void *&)tlsContext.tls_9878))
        ((void *&)tlsContext.tls_9878) = (char *)__iob_func() + 0x20;
    int result = dboutputToDbOutputStream(s);
    _ReadWriteBarrier();
    return result;
}
