// Installing the inline-decision constants into the thread-local state.
#include "fleet/tuple_s012.h"
#include "context.h"

class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;

struct tagINLINECONSTS { int values[0x30]; };
extern tagINLINECONSTS InlWvmConsts, InlNativeByteConsts, InlNativeConsts;

struct ProfileState {
    char pad_0[0x398];
    unsigned char flag_398;
};

// @ 0x10093be0 forced 0,2,4,5,1/3
void __fastcall InlSetConsts()
{
    tagINLINECONSTS *src;
    if (((ProfileState *)tlsContext.module)->flag_398 & 2) {
        src = &InlWvmConsts;
    } else {
        src = &InlNativeConsts;
        if (PogoMasterFlag.value) {
            if (*(int *)((char *)*(void **)((char *)tlsContext.funcSymbol + 0x58) + 0xfc) & 0x40000)
                src = &InlNativeByteConsts;
        } else {
            src = &InlNativeByteConsts;
        }
    }
    for (int i = 0; i < 0x2f; ++i)
        (&tlsContext.tls_eae4)[i] = src->values[i];
}
