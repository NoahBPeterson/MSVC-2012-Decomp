// build: /GS ltcg
// Wide-character entry point for creating a source file record.
#include <malloc.h>

extern "C" {
__declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned, unsigned, const wchar_t *, int, char *, int, const char *, const char *);
void __fastcall DbgNewSourceFile(char *, unsigned char, unsigned, unsigned);
}

// @ 0x101bf300 forced frame align pad
extern "C" void __fastcall DbgNewSourceFileW(unsigned wstr, unsigned char b, unsigned a3, unsigned a4)
{
    int n = WideCharToMultiByte(0xfde9, 0, (const wchar_t *)wstr, -1, 0, 0, 0, 0);
    char *buf = (char *)_alloca(n);
    WideCharToMultiByte(0xfde9, 0, (const wchar_t *)wstr, -1, buf, n, 0, 0);
    DbgNewSourceFile(buf, b, a3, a4);
}
