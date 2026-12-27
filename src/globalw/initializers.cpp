// One-word global initialisers from globalw.obj: each clears the wrapped global it names.
#include "startup.h"

struct tagSYMBOL;

// @ 0x102954d0 exact
AccessControlled<int, ValidateNoWorkerWrite> FWvmAmbientManaged;

// @ 0x102954e0 exact
AccessControlled<int, ValidateNoWorkerWrite> FWvmMbRequiresIndir;

// @ 0x102954f0 exact
AccessControlled<int, ValidateNoWorkerWrite> FWvmSIAuthor;

// @ 0x10295500 exact
AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

// @ 0x10295510 exact
AccessControlled<int, ValidateNoWorkerWrite> FWvmWinCE;

// @ 0x10295520 exact
AccessControlled<unsigned long, ValidateNoWorkerWrite> WvmFuncPtrRelocsKey;

// @ 0x10295530 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> WvmIndirCallSymbol;

// @ 0x10295540 exact
AccessControlled<tagSYMBOL *, NoValidation> WvmSsrCallUnwindDelDtor;

// @ 0x10295550 exact
AccessControlled<tagSYMBOL *, NoValidation> WvmSsrCallUnwindDtor;

// @ 0x10295560 exact
AccessControlled<tagSYMBOL *, NoValidation> WvmSsrCallUnwindVecDtor;
