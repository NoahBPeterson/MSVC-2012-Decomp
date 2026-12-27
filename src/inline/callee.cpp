// Register-preservation information about a callee.
#include "fleet/tuple_s012.h"
#include "context.h"

struct tagSYMBOL;

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern tagSYMBOL *__fastcall GetCandidateEntry(Tuple *t);
class BottomUpInformation {
public:
    static bool __fastcall IsReadDeterministic(tagSYMBOL *s);
};
extern int __fastcall SSGetIsExpanding(tagSYMBOL *s);

// @ 0x101c9e20 exact
unsigned char __fastcall InlGetCalleeRegPres(Tuple *t)
{
    tagSYMBOL *sym = GetCandidateEntry(t);
    if (sym && tlsContext.optimizing != 0 && *(int *)((char *)sym + 0x58) != 0) {
        if ((BottomUpInformation::IsReadDeterministic(sym) || NoCodeGenPass.value != 0) &&
            !SSGetIsExpanding(sym))
            return *(unsigned char *)((char *)*(void **)((char *)sym + 0x58) + 0xf1);
    }
    return tlsContext.tls_eb68;
}
