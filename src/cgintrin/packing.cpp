#include "context.h"
struct Features {
    char field_0[3];
    unsigned char sse41, avx;
};
struct Module {
    char field_0[0x360];
    Features features;
};

__forceinline Features *targetFeatures()
{
    Features *features = &((Module * volatile&)tlsContext.module)->features;
    // Keep the feature table's common displacement in a register.
    __assume(features != 0);
    return features;
}

// @ 0x101b40e0 forced 0,1,5,6/2,3,4; speed off
int CgiRequireScalarStoresForPacking(int intrinsic)
{
    switch (intrinsic) {
    case 0x30f:
    case 0x318: {
        unsigned char sse41 = targetFeatures()->sse41;
        if (!sse41 && !targetFeatures()->avx)
            return 1;
        break;
    }
    default:
        return 0;
    }
    return 0;
}

// @ 0x101b3760 forced 0,1,2,3,5,13,14,15,4,17,6,7,16/8,9,10,11,12; speed off
int CgiInsertInstrAvailableForPacking(int intrinsic)
{
    if (intrinsic <= 0x317) {
        if (intrinsic == 0x317)
            return 1;
        if (intrinsic > 0x1ff) {
            if (intrinsic <= 0x2ae)
                return 0;
            // Keep the 0x30d exception explicit to reproduce the two comparisons.
            if (intrinsic != 0x30d) {
                if (intrinsic == 0x30e)
                    return 1;
            }
        }
    } else if (intrinsic != 0x318 && intrinsic != 0x546) {
        if (intrinsic == 0x839)
            return 0;
        if (intrinsic > 0x83e) {
            if (intrinsic == 0x83f)
                return 0;
        }
        return 1;
    }
    unsigned char sse41 = targetFeatures()->sse41;
    if (sse41 || targetFeatures()->avx)
        return 1;
    return 0;
}
