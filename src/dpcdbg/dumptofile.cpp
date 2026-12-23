// build: /Zc:wchar_t-
// Writes the stream's bytes to the named file.
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#pragma intrinsic(wcslen)
extern const unsigned short g_1003ec80[];
extern const char g_1003ec78[];
__declspec(noreturn) void __fastcall assert(const unsigned short *, int);
void *__cdecl operator new[](size_t);
__declspec(dllimport) void __cdecl operator delete[](void *);
struct CMemoryIStream {
    void *vtable;
    unsigned size;
    char *data;
    unsigned position;
    void DumpToFile(const unsigned short *filename);
};
// @ 0x1023e5d0 exact
void CMemoryIStream::DumpToFile(const unsigned short *filename)
{
    size_t n = wcslen((const wchar_t *)filename) + 1;
    size_t converted = 0;
    char *buf = new char[n];
    wcstombs_s(&converted, buf, n, (const wchar_t *)filename, (size_t)-1);
    FILE *f = 0;
    if (fopen_s(&f, buf, g_1003ec78))
        assert(g_1003ec80, 0x2ed);
    fwrite(data, 1, size, f);
    fclose(f);
    delete[] buf;
}
