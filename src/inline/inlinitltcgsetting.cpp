// Scales the inliner's limits by the size of the program a link-time compilation sees and copies them to this thread.
#include "context.h"
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
#include "inlineconsts.h"
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern tagINLINECONSTS InlNativeConsts;
extern tagINLINECONSTS InlNativeByteConsts;
// @ 0x101369b0 forced 0,1,2,4,5,6,8,9,10,12,13,14,15,21,22,23,3,11,7,16,17,18,19,20
void InlInitLtcgSetting(unsigned __int64 size)
{
    if (size <= 50000) {
        InlNativeByteConsts.speedLimit += 20;
        InlNativeByteConsts.foldCmpSpeedWeight += 10;
    } else if (size <= 100000) {
        InlNativeByteConsts.speedLimit += 10;
        InlNativeByteConsts.foldCmpSpeedWeight += 5;
    } else if (size <= 500000)
        InlNativeByteConsts.speedLimit += 5;
    else if (size <= 1500000)
        InlNativeByteConsts.speedLimit -= 3;
    else if (size <= 2500000)
        InlNativeByteConsts.speedLimit -= 5;
    else
        InlNativeByteConsts.speedLimit -= 10;
    if (PogoMasterFlag.value)
        (tagINLINECONSTS &)tlsContext.tls_eae4 = InlNativeConsts;
    else
        (tagINLINECONSTS &)tlsContext.tls_eae4 = InlNativeByteConsts;
}
