// Checking the attributes of an inlinee after canonicalisation.
#include "context.h"
#include "accesscontrolled.h"
struct tagFUNC;
class Tuple;

extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
void __fastcall PogoInlineWarn(tagFUNC *f, Tuple *t, char *msg);

// @ 0x1017f980 forced 0,6,7,1,2,5/3,4
int __fastcall InlCheckInlineeAttribsPostCanon(tagFUNC *f, Tuple *t, int a, int b)
{
    if (a == 0 || b == 0)
        return 1;
    if (NoCodeGenPass.value == 0 && tlsContext.profileMode == 2)
        PogoInlineWarn(f, t, "EH/UDT conflict");
    return 0;
}
