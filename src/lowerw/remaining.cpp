// Remaining lowerw.obj functions. Best-effort source with notes where codegen still differs.
#include "fleet/lowerw_s007.h"
#include <string.h>

void __fastcall WvmLowerSrcToTmp(Tuple *, Tuple *);

// @ 0x101f3b50 exact
void __fastcall WvmLowerSrcsToTmps(Tuple *t)
{
    switch (t->opcode) {
    case 0x50d:
    case 0x50f:
    case 0x510:
    case 0x514:
    case 0x515:
    case 0x516:
    case 0x517:
    case 0x51d:                                     // operations with one source
        WvmLowerSrcToTmp(t, t->src);
        break;
    case 0x52c:
    case 0x52d:
    case 0x52e:
    case 0x530:
    case 0x531:
    case 0x532:
    case 0x533:
    case 0x534:
    case 0x535:
    case 0x537:
    case 0x53d:
    case 0x53f:
    case 0x540:
    case 0x541:
    case 0x542:
    case 0x543:
    case 0x544:                                     // with two
        WvmLowerSrcToTmp(t, t->src);
        WvmLowerSrcToTmp(t, t->src->next);
        break;
    }
}
