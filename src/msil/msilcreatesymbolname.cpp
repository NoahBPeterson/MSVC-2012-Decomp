// build: /Zc:wchar_t-
// Builds a member's symbol name from its class and name, then its signature in hex.
#include <stdio.h>
#include <string.h>
#pragma intrinsic(strlen)
__declspec(noreturn) void assert(const unsigned short *, int);
void MSILCreateNameFromSig(char *const, unsigned long, const unsigned char *, unsigned long);
// @ 0x101fd070 forced 0,1,2,3,4,5,8,6,7,9,11,12,10
void MSILCreateSymbolName(char *const buf, unsigned long size, char *scope, char *name, const unsigned char *sig, unsigned long len)
{
    unsigned n = strlen(name) + 3;
    if (scope) {
        n += strlen(scope) + 1;
        if (n >= 0x101f)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\msil.c", 0x1742);
        sprintf_s(buf, 0x101f, "?%s.%s@@", scope, name);
    } else {
        if (n >= 0x101f)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\msil.c", 0x1748);
        sprintf_s(buf, 0x101f, "?%s@@", name);
    }
    MSILCreateNameFromSig(buf + n, 0x101f - n, sig, len);
}
