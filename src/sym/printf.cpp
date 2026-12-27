// The secure CRT snprintf template, instantiated with a fixed buffer size.
#include <cstdarg>

extern "C" __declspec(dllimport) int __cdecl _vsnprintf_s(char *, size_t, size_t, const char *, va_list);

// The array form of the runtime library's header, compiled once for the symbol names.
template <size_t size> int __cdecl _snprintf_s(char (&buffer)[size], size_t count, const char *format, ...);
// @ 0x101e6700 exact
template <> int __cdecl _snprintf_s<0x1037>(char (&buffer)[0x1037], size_t count, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    return _vsnprintf_s(buffer, sizeof(buffer), count, format, args);
}
