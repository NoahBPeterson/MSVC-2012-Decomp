// Bottom-up interface information read by the global optimiser.
#include "bottomup.h"


// @ 0x101a85f0 exact
bool BottomUpInformation::get_ipRecursive()
{
    if (CanReadRealValue())
        return ipRecursive;
    return 0;
}

// @ 0x10050f10 exact
bool BottomUpInformation::get_ipHasOnlyCanCseIntrinsics()
{
    if (CanReadRealValue())
        return ipHasOnlyCanCseIntrinsics;
    return 0;
}
