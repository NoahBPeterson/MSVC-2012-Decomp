// One-word global initialisers from globalsmd.obj: each stores the start value of the wrapped global it names.
#include "startup.h"

// @ 0x10297020 exact
AccessControlled<int, ValidateNoWorkerWrite> NoPrefetch;

// @ 0x10297030 exact
AccessControlled<unsigned long, ValidateNoWorkerWrite> Seg_align(0x20);

// @ 0x10297040 exact
AccessControlled<long, ValidateNoWorkerWrite> StackThreshold(0x1000);
