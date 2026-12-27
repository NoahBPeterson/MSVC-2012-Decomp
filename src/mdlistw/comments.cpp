// Printing source comments around the emitted code and symbols.
#include "fleet/mdlistw_s058.h"
#include "context.h"

// @ 0x101f4bc0 exact
void __fastcall WvmMdPrintComment(Tuple *instr, char *text, int count)
{
    if ((((tagMDOPTIONS *)tlsContext.module)->flags & 8) && count > 0) {
        LiNextComment(1);
        tlsContext.column += LiPrint("bytes=%d", count);
    }
}
