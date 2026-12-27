// Lifetime count of a callee in an inline candidate.
#include "fleet/tuple_s012.h"
#include "context.h"

struct tagSYMBOL;

class ValidateNoWorkerWrite {
};
template <class T, class V> class AccessControlled {
    T value;

public:
    operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern tagSYMBOL *__fastcall GetCandidateEntry(Tuple *t);
class BottomUpInformation {
public:
    static bool __fastcall IsReadDeterministic(tagSYMBOL *sym);
};
extern int __fastcall SSGetIsExpanding(tagSYMBOL *s);

// @ 0x101c9db0 exact
unsigned char __fastcall InlGetCalleeMaxLifeTimes(Tuple *t)
{
    tagSYMBOL *sym = GetCandidateEntry(t);
    if (sym && tlsContext.optimizing != 0 && *(int *)((char *)sym + 0x58) != 0) {
        if ((BottomUpInformation::IsReadDeterministic(sym) || NoCodeGenPass != 0) && !SSGetIsExpanding(sym))
            return *(unsigned char *)((char *)*(void **)((char *)sym + 0x58) + 0xf2);
    }
    return tlsContext.tls_eb6c;
}
