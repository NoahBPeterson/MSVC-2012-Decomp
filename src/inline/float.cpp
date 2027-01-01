// Bottom-up interface flags for floating point.
#include "bottomup.h"

// @ 0x1004f530 exact
void BottomUpInformation::set_hasNoFloat(bool value)
{
    if (CanWriteRealValue())
        hasNoFloat = value;
}
