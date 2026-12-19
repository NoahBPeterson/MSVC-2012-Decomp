// Bottom-up information: whether its real values may be written yet.
#include "bottomup.h"
#include "pogocg.h"

extern __declspec(thread) int tls_dd00;         // a state of the thread; what it counts is not known

// The real values may be written while there is a call graph and the thread's tls_dd00 is 0.
// @ 0x10050d70 exact
bool BottomUpInformation::CanWriteRealValue()
{
    return CGnodes.value != 0 && tls_dd00 == 0;
}
