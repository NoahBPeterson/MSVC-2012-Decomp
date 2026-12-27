// Allocate a temporary region at an aligned address inside the temp area.
#include "context.h"
__declspec(noreturn) void __cdecl fatal(int code, ...);

long __fastcall align_base(long base, long aligned, long alignment);

// @ 0x10047e30 forced 0,2,3,5,1,4; reg result ecx; reg end eax; shrinkwrap off
long __fastcall allotemp(long size, long align)
{
    long a = align;
    long aligned = size;
    if (!a)
        a = ((long &)tlsContext.default_align);
    else
        aligned = (size - 1 + a) & ~(a - 1);
    long result = align_base(((long &)tlsContext.temp_base), aligned, a);
    long end = result + aligned;
    ((long &)tlsContext.temp_base) = end;
    if (end > 0x7a120000)
        fatal(0x7e, L"2G");
    return result;
}
