// Publishes frame metrics from the current function into BottomUpInformation.
#include "bottomup.h"
#include "func.h"
#include "context.h"


// @ 0x1004f610 forced conv ?CanWriteRealValue@BottomUpInformation@@AAE_NXZ dead=0
void BottomUpInformation::PublishFrame()
{
    if (CanWriteRealValue())
        field_34 = tlsContext.func->length_int;
    if (CanWriteRealValue())
        field_30 = tlsContext.func->frameSize_int;
}
