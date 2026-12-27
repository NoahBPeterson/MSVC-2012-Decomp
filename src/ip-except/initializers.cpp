// One-word global initialisers from ip-except.obj: each clears the wrapped
// global it names. The function carries its address.
#include "startup.h"

namespace InterProceduralExceptionOptimization {
extern AccessControlled<unsigned char, ValidateNoWorkerWrite> TreatExternalCallsOptimistically;
}

// @ 0x10283d40 exact
AccessControlled<unsigned char, ValidateNoWorkerWrite> InterProceduralExceptionOptimization::TreatExternalCallsOptimistically;
