// Formatted POGO log print through a stack buffer.
// build: /GS
#include <stdarg.h>

extern "C" __declspec(dllimport) int __cdecl _vsnprintf_s(char *, size_t, size_t, const char *, va_list);
int PogoWriteLog(const char *format, ...);

