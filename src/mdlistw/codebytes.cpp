// Printing the raw emitted code bytes in the listing.
#include "fleet/mdlistw_s058.h"

// @ 0x101f4b00 exact
void __fastcall MdPrintCodeBytes(long start, int count, char *bytes)
{
    LiSetColumn(2);
    tls_98a0 += LiPrint("%05lx", start);
    LiIndent(1);
    int saved = tls_98a0;
    for (int i = 1; i <= count; i++) {
        tls_98a0 += LiPrint("%02x", (unsigned char)bytes[i - 1]);
        if (i != count) {
            if (i % 5 != 0) {
                tls_98a0 += LiPrint(" ");
            } else {
                tls_98a0 = 0;
                LiPrint(szNewline);
                LiIndent(saved);
            }
        }
    }
}

// The same again for the listing of the abstract machine. The linker keeps one copy of the two.
void __fastcall WvmMdPrintCodeBytes(long start, int count, char *bytes)
{
    LiSetColumn(2);
    tls_98a0 += LiPrint("%05lx", start);
    LiIndent(1);
    int saved = tls_98a0;
    for (int i = 1; i <= count; i++) {
        tls_98a0 += LiPrint("%02x", (unsigned char)bytes[i - 1]);
        if (i != count) {
            if (i % 5 != 0) {
                tls_98a0 += LiPrint(" ");
            } else {
                tls_98a0 = 0;
                LiPrint(szNewline);
                LiIndent(saved);
            }
        }
    }
}

// That machine has nothing to print at the end of a segment. The linker keeps one copy of this and of DagGetNoFuncUnit.
tagSYMBOL *LiMdWvmPrintSegEnd(tagSYMBOL *)
{
    return 0;
}
