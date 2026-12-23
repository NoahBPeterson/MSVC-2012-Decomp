// Builds a member's symbol name from its class and name, then its signature in hex.
#include <stdio.h>
#include <string.h>
#pragma intrinsic(strlen)
extern unsigned short g_1003be00[];
extern char g_1003beac[];
extern char g_1003beb8[];
__declspec(noreturn) void assert(const unsigned short *, int);
void MSILCreateNameFromSig(char *const, unsigned long, const unsigned char *, unsigned long);
// @ 0x101fd070 forced 0,1,2,3,4,5,8,6,7,9,11,12,10
void MSILCreateSymbolName(char *const buf, unsigned long size, char *scope, char *name, const unsigned char *sig, unsigned long len)
{
    unsigned n = strlen(name) + 3;
    if (scope) {
        n += strlen(scope) + 1;
        if (n >= 0x101f)
            assert(g_1003be00, 0x1742);
        sprintf_s(buf, 0x101f, g_1003beac, scope, name);
    } else {
        if (n >= 0x101f)
            assert(g_1003be00, 0x1748);
        sprintf_s(buf, 0x101f, g_1003beb8, name);
    }
    MSILCreateNameFromSig(buf + n, 0x101f - n, sig, len);
}
