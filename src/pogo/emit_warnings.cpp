// Emits the once-per-compilation warning when Pogo has been disabled completely.
#include "context.h"
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    T value;
};

extern AccessControlled<int, ValidateNoWorkerWrite> PogoDisableCompletely;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoDisableCompletelyAlreadyWarned;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> PogoPGDName;

extern "C" long __cdecl _InterlockedOr(volatile long *, long);
#pragma intrinsic(_InterlockedOr)
int __fastcall WillEmitWarning(unsigned int, int);
void __cdecl warning(unsigned int, int, ...);

// @ 0x100f8100 forced 0,5/1,2,3,4
void __fastcall PogoEmitWarnings()
{
    if (!PogoDisableCompletely.value)
        return;
    if (!WillEmitWarning(1, 0x3c1))
        return;
    if (_InterlockedOr((volatile long *)&PogoDisableCompletelyAlreadyWarned.value, 1) != 0)
        return;
    unsigned short *saved = tlsContext.tls_dcc4;
    tlsContext.tls_dcc4 = (unsigned short *)PogoPGDName.value;
    warning(1, 0x3c1, PogoPGDName.value);
    tlsContext.tls_dcc4 = saved;
}
