// build: /GS /Zc:wchar_t-
// Maps an intermediate-language file, named by a base and a suffix, for reading.
#include <string.h>
#pragma intrinsic(wcslen)
struct _iobuf;
extern "C" __declspec(dllimport) int __cdecl wcscpy_s(unsigned short *, unsigned, const unsigned short *);
extern "C" __declspec(dllimport) int __cdecl wcscat_s(unsigned short *, unsigned, const unsigned short *);
extern "C" __declspec(dllimport) int __cdecl _wfopen_s(_iobuf **, const unsigned short *, const unsigned short *);
__declspec(noreturn) void assert(const unsigned short *, int);
struct tagILMAP {
    char *cur;
    char *start;
    unsigned size;
};
char *FMapFile(unsigned short *, unsigned *, unsigned, unsigned);
// @ 0x100fba90 forced 0,1,2,3,4,6/5
void ilmap_open(unsigned short *base, unsigned short *suffix, tagILMAP *map)
{
    unsigned short path[260];
    if (wcslen(base) + wcslen(suffix) >= 260)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\ioin.c", 0x1f8);
    wcscpy_s(path, 260, base);
    wcscat_s(path, 260, suffix);
    map->cur = map->start = FMapFile(path, &map->size, 0, 0);
}
