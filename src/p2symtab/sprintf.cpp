// p2symtab.obj: formatted output into a buffer of a size the compiler knows.
#include <stdarg.h>

extern "C" __declspec(dllimport) int __cdecl vsprintf_s(char *buffer, unsigned size, const char *format, va_list args);

// Into a buffer whose size is part of its type: the runtime size check is the template's.
template <size_t N> int sprintf_s(char (&buffer)[N], const char *format, ...)
{
    va_list args;
    va_start(args, format);
    int done = vsprintf_s(buffer, N, format, args);
    va_end(args);
    return done;
}
// @ 0x1019b7e0 exact
template int sprintf_s<4128>(char (&)[4128], const char *, ...);
