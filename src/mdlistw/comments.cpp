// Printing source comments around the emitted code and symbols.
#include "fleet/mdlistw_s058.h"

// @ 0x101f4bc0 exact
void __fastcall WvmMdPrintComment(Tuple *instr, char *text, int count)
{
    if ((tls_850->flags & 8) && count > 0) {
        LiNextComment(1);
        tls_98a0 += LiPrint("bytes=%d", count);
    }
}
