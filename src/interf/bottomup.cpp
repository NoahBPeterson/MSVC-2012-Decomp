// Bottom-up interface information: guarded reads and writes of stored flags.
#include "bottomup.h"
#include "internal.h"


// @ 0x101ccff0 exact
void BottomUpInformation::set_hasInfiniteLoop(bool value)
{
    if (CanWriteRealValue())
        byte_3b |= 2;
}

// @ 0x101cd010 exact
void BottomUpInformation::set_ipIsDeadStoreable(bool value)
{
    if (CanWriteRealValue())
        byte_3a |= 4;
}

// @ 0x101cd030 exact
void BottomUpInformation::set_ipPogoWillReturn(bool value)
{
    if (CanWriteRealValue())
        byte_39 |= 0x40;
}

// @ 0x101ccfd0 exact
bool BottomUpInformation::get_ipPogoWillReturn()
{
    if (CanReadRealValue())
        return ipPogoWillReturn;
    return 0;
}

// @ 0x1004f570 exact
void BottomUpInformation::set_ipNoGlobalStateMods(bool value)
{
    if (CanWriteRealValue())
        ipNoGlobalStateMods = value;
}
