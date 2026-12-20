// Formatted narrow debug print: format into a char buffer, widen to UTF-8 -> UTF-16, hand to dbprint_help.
// build: /GS
#include <stdarg.h>
#include <string.h>
#pragma intrinsic(strlen)   // the original expands the length scan in place at each use

extern "C" __declspec(dllimport) int __cdecl _vsnprintf_s(char *, unsigned int, unsigned int, const char *, va_list);
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned, unsigned, const char *, int, unsigned short *, int);
extern "C" char *__fastcall getmem(unsigned, unsigned);
int __fastcall dbprint_help(unsigned short const *);

// @ 0x101c0580 open 92% frame: all instructions match; the original frame is 0x1810 bytes (cookie at ebp-8, narrow buffer at ebp-0x80c), the build 0x1804; the slot at ebp-4 above the cookie is the whole-program pad (c2force only); narrow char[0x808] gives 3 bytes off but is a fudge; 4 bytes at the frame bottom unexplained
int __cdecl dbprint(const char *fmt, ...)
{
    char narrow[0x800];
    unsigned short wide[0x800];
    char *out = narrow;
    unsigned int need = strlen(fmt) + 0x209;
    unsigned short *w = wide;
    if (need > 0x800)
        out = getmem(8, need);
    va_list args;
    va_start(args, fmt);
    _vsnprintf_s(out, need, -1, fmt, args);
    va_end(args);
    if (strlen(out) * 2 + 2 > 0x800)
        w = (unsigned short *)getmem(8, strlen(out) * 2 + 2);
    MultiByteToWideChar(0xfde9, 0, out, -1, w, strlen(out) + 1);
    return dbprint_help(w);
}
