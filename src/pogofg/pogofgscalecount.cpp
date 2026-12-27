// Scales a count to the profile's total, as a log scale when the new colouring is on.
#include "context.h"
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> UseNewColor;
#include "accessors.h"
CHECKED_READ(tls_10860)
// @ 0x1020e260 forced 0,1,2,3,4,5,6,7,9,8,10,11,12,13,14,15,16
unsigned PogoFgScaleCount(__int64 count)
{
    if (!Read_tls_10860(&tlsContext))
        return UseNewColor.value == 0;
    if (count < 0)
        count = 0;
    unsigned scaled = (count ? (unsigned)(count * 10000 / Read_tls_10860(&tlsContext)) : 0) + 1;
    if (UseNewColor.value) {
        int bits = 0;
        while (scaled >>= 1)
            bits++;
        scaled = (bits + 1) / 2;
    }
    return scaled;
}
