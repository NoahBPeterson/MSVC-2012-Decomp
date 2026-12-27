// One-word global initialisers from pogo.obj. The first two globals have
// no public names, so they carry their addresses.
#include "startup.h"

struct tagARC;

struct _iobuf;

// @ 0x10295e60 exact
AccessControlled<unsigned *, ValidateNoWorkerWrite> g_103fa1ec;

// @ 0x10295e70 exact
AccessControlled<tagARC **, ValidateNoWorkerWrite> g_103fa1e8;

// @ 0x10295e80 exact
AccessControlled<int, ValidateNoWorkerWrite> FPogoOverride;

// @ 0x10295e90 exact
AccessControlled<int, ValidateNoWorkerWrite> PogoDisableCompletely;

// @ 0x10295ea0 exact
AccessControlled<int, ValidateNoWorkerWrite> PogoDisableCompletelyAlreadyWarned;

// @ 0x10295eb0 exact
AccessControlled<unsigned short *, ValidateNoWorkerWrite> PogoFilename;

// @ 0x10295ec0 exact
AccessControlled<int, ValidateNoWorkerWrite> PogoHotRegionThreshold(0x63);

// @ 0x10295ed0 exact
AccessControlled<int, ValidateNoWorkerWrite> PogoIncrementalAllowed;

// @ 0x10295ee0 exact
AccessControlled<int, ValidateNoWorkerWrite> PogoInlineSpeedSizeRatio(5);

// @ 0x10295ef0 exact
AccessControlled<int, ValidateNoWorkerWrite> PogoInlineThreshold(0x32);

// @ 0x10295f00 exact
AccessControlled<_iobuf *, ValidateNoWorkerWrite> PogoLogFile;

// @ 0x10295f10 exact
AccessControlled<unsigned short *, ValidateNoWorkerWrite> PogoLogFilename;

// @ 0x10295f20 exact
AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;

// @ 0x10295f30 exact
AccessControlled<int, ValidateNoWorkerWrite> PogoNoMDSThunks;

// @ 0x10295f40 exact
AccessControlled<int, ValidateNoWorkerWrite> PogoSpeedThreshold(0x32);

// @ 0x10295f50 exact
InterlockedCounter<int> PogoStaInstLiveCount;

// @ 0x10295f60 exact
extern const TupleType g_103fa1f0; const TupleType g_103fa1f0(TY_SIGNED, 4);

// @ 0x10295f70 exact
TupleType g_103fa1f4(TY_SIGNED, 8);

// @ 0x10295f80 exact
TupleType g_103fa1f8(TY_UNSIGNED, 4);

// @ 0x10295f90 exact
TupleType g_103fa1fc(TY_VOID, 0);
