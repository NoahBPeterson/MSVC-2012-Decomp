// build: /GS /Zc:wchar_t-
// Formats a debug message, turns it into wide characters and prints it.
#include <stdarg.h>
#include <string.h>
#pragma intrinsic(strlen)
extern "C" __declspec(dllimport) int __cdecl _vsnprintf_s(char *, unsigned, unsigned, const char *, va_list);
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned, unsigned long, const char *, int, unsigned short *, int);
char *getmem(unsigned, unsigned);
int sub_101c06d0(const unsigned short *); // dbprint_help: its public name says cdecl, the code passes the text in ecx
// @ 0x101c0580 forced frame align pad
int __cdecl dbprint(const char *format, ...)
{
    char text[0x800];
    unsigned short wide[0x800];
    char *out = text;
    va_list args;
    unsigned size = strlen(format) + 0x209;
    unsigned short *wideOut = wide;
    if (size > sizeof(text))
        out = getmem(8, size);
    va_start(args, format);
    _vsnprintf_s(out, size, (unsigned)-1, format, args);
    if (strlen(out) * 2 + 2 > 0x800)
        wideOut = (unsigned short *)getmem(8, strlen(out) * 2 + 2);
    MultiByteToWideChar(65001, 0, out, -1, wideOut, strlen(out) + 1);
    return sub_101c06d0(wideOut);
}
