// Bottom-up information: whether its real values may be written yet.
#include "bottomup.h"
#include "pogocg.h"
#include "context.h"

// The real values may be written while there is a call graph and the thread's tlsContext.tls_dd00 is 0.
// @ 0x10050d70 exact
bool BottomUpInformation::CanWriteRealValue()
{
    return CGnodes.value != 0 && tlsContext.tls_dd00 == 0;
}
