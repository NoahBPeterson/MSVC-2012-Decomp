// Printing floating-point data in the emitted listing.
#include "fleet/mdlistw_s058.h"
#include "context.h"

// @ 0x101f4c10 exact
void __fastcall WvmMdPrintFloatObject(int kind, char *data, long count)
{
    switch (kind) {
    case 0x1008:
        do {
            tlsContext.column = 0;
            LiPrint(szNewline);
            LiSetColumn(8);
            tlsContext.column += LiPrint(".double");
            LiSetColumn(16);
            tlsContext.column += LiPrint("%g", *(double *)data);
        } while (--count);
        break;
    case 0x1004:
        do {
            tlsContext.column = 0;
            LiPrint(szNewline);
            LiSetColumn(8);
            tlsContext.column += LiPrint(".float");
            LiSetColumn(16);
            tlsContext.column += LiPrint("%g", *(float *)data);
        } while (--count);
        break;
    default:
        __assume(0);
    }
}
