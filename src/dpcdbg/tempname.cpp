// build: /GS /Zc:wchar_t-
// The name of a temporary file for the debug information.
#include <stddef.h>
#pragma intrinsic(_alloca)
extern "C" void *__cdecl _alloca(size_t);

extern "C" __declspec(dllimport) int __cdecl wcscpy_s(wchar_t *, size_t, const wchar_t *);
extern "C" __declspec(dllimport) unsigned long __stdcall GetTempPathW(unsigned long, wchar_t *);
extern "C" __declspec(dllimport) unsigned __stdcall GetTempFileNameW(const wchar_t *, const wchar_t *, unsigned,
                                                                     wchar_t *);

char *getmem(unsigned pool, unsigned size);

enum { MAX_PATH_ = 260, MAX_DIRECTORY = MAX_PATH_ - 13, POOL = 8, LONG_PATH = 0x203c };

// @ 0x1023f680 exact
wchar_t *sub_1023f680()
{
    wchar_t *directory = (wchar_t *)_alloca((MAX_DIRECTORY + 1) * sizeof(wchar_t));
    if (!GetTempPathW(MAX_DIRECTORY, directory) && wcscpy_s(directory, MAX_DIRECTORY, L"."))
        return 0;
    wchar_t *name = (wchar_t *)getmem(POOL, LONG_PATH);
    return GetTempFileNameW(directory, L"dp_", 0, name) ? name : 0;
}
