// build: /GS /Zc:wchar_t-
// Opens an intermediate-language file, named by a base and a suffix, as a stream.
#include <string.h>
#pragma intrinsic(wcslen)
struct _iobuf;
extern "C" __declspec(dllimport) int __cdecl wcscpy_s(unsigned short *, unsigned, const unsigned short *);
extern "C" __declspec(dllimport) int __cdecl wcscat_s(unsigned short *, unsigned, const unsigned short *);
extern "C" __declspec(dllimport) int __cdecl _wfopen_s(_iobuf **, const unsigned short *, const unsigned short *);
__declspec(noreturn) void assert(const unsigned short *, int);
unsigned short *__NMSG_TEXT(unsigned);
__declspec(noreturn) void io_fatal(int, unsigned short *, unsigned short *);
extern const unsigned short g_1001a6b8[];
extern const unsigned short g_1001648c[];
struct tagILMAP {
    char *cur;
    char *start;
    unsigned size;
};
// @ 0x1012e8d0 forced 0,1,2,3,4,5,7,9/6,8
_iobuf *il_file(unsigned short *base, unsigned short *suffix, unsigned short *)
{
    unsigned short path[260];
    _iobuf *file = 0;
    if (wcslen(base) + wcslen(suffix) < 260) {
        wcscpy_s(path, 260, base);
        wcscat_s(path, 260, suffix);
        if (_wfopen_s(&file, path, g_1001648c))
            io_fatal(0x53, __NMSG_TEXT(0xd3), path);
        return file;
    }
    assert(g_1001a6b8, 0x21c);
}
