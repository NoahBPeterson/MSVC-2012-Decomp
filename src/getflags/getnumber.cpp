// build: /Zc:wchar_t-
// Parses a number argument of a command-line flag.
#include <stdlib.h>
#include <errno.h>

// Declared here: <wctype.h> would turn these into iswctype() calls, the original calls the imports.
extern "C" __declspec(dllimport) int __cdecl iswspace(unsigned short);
extern "C" __declspec(dllimport) int __cdecl iswdigit(unsigned short);

void __declspec(noreturn) __cdecl fatal(int code, ...);

// @ 0x100f9920 layout
int __fastcall getnumber(const wchar_t *arg)
{
    const wchar_t *p = arg;
    wchar_t *end;

    while (iswspace(*p))
        p++;
    if (!iswdigit(*p) && *p != L'-')
        fatal(0x31, arg);
    errno = 0;
    long n = wcstol(p, &end, 0);
    if (errno != ERANGE && *end == 0)
        return n;
    fatal(0x31, arg);
}
