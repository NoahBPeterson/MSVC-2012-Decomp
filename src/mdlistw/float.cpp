// Printing floating-point data in the emitted listing.
#include "fleet/mdlistw_s058.h"

// @ 0x101f4c10 exact
void __fastcall WvmMdPrintFloatObject(int kind, char *data, long count)
{
    switch (kind) {
    case 0x1008:
        do {
            tls_98a0 = 0;
            LiPrint(szNewline);
            LiSetColumn(8);
            tls_98a0 += LiPrint(g_1003ae6c);
            LiSetColumn(16);
            tls_98a0 += LiPrint(g_1003aec4, *(double *)data);
        } while (--count);
        break;
    case 0x1004:
        do {
            tls_98a0 = 0;
            LiPrint(szNewline);
            LiSetColumn(8);
            tls_98a0 += LiPrint(g_1003aebc);
            LiSetColumn(16);
            tls_98a0 += LiPrint(g_1003aec4, *(float *)data);
        } while (--count);
        break;
    default:
        __assume(0);
    }
}
