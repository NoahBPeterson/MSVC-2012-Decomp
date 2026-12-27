// One-word global initialisers from globalsmd.obj (AlignmentInfo to
// NColMdYMMX256RegsMasterBv): each sets the wrapped global it names. The functions
// have no public names and carry their addresses; the globals have theirs.
#include "startup.h"

struct tagBV;
struct tagSYMBOL;
class InitEHDataSeg;

extern rwlock *global_symtab_lock;

// The register allocator's master bit vectors, one for each register class or preference.

// @ 0x10296e60 exact
AccessControlled<int, ValidateNoWorkerWrite> AlignmentInfo;

// @ 0x10296e70 exact
AccessControlled<long, ValidateNoWorkerWrite> DataThreshold(0x7fff);

// @ 0x10296e80 exact
SingletonPtr<tagSYMBOL *, global_symtab_lock, InitEHDataSeg> EHDataSeg;

// @ 0x10296e90 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> ImageBaseSsr;

// @ 0x10296ea0 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdAntiPrefR12MasterBv;

// @ 0x10296eb0 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdAntiPrefR12RBPR13MasterBv;

// @ 0x10296ec0 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdAntiPrefRBPR13MasterBv;

// @ 0x10296ed0 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdDoubleFloatRegsMasterBv;

// @ 0x10296ee0 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdExtByteRegsMasterBv;

// @ 0x10296ef0 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdExtDWordRegsMasterBv;

// @ 0x10296f00 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdExtQWordRegsMasterBv;

// @ 0x10296f10 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdExtWordRegsMasterBv;

// @ 0x10296f20 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdIntByteRegsMasterBv;

// @ 0x10296f30 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdIntDWordRegsMasterBv;

// @ 0x10296f40 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdIntQWordRegsMasterBv;

// @ 0x10296f50 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdIntWordRegsMasterBv;

// @ 0x10296f60 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdMMXRegsMasterBv;

// @ 0x10296f70 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdSingleFloatRegsMasterBv;

// @ 0x10296f80 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdXMMX128RegsMasterBv;

// @ 0x10296f90 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdXMMX32RegsMasterBv;

// @ 0x10296fa0 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdXMMX64RegsMasterBv;

// @ 0x10296fb0 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdXMMXD128RegsMasterBv;

// @ 0x10296fc0 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdXMMXD32RegsMasterBv;

// @ 0x10296fd0 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdXMMXD64RegsMasterBv;

// @ 0x10296fe0 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdXMMXI128RegsMasterBv;

// @ 0x10296ff0 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdXMMXI32RegsMasterBv;

// @ 0x10297000 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdXMMXI64RegsMasterBv;

// @ 0x10297010 exact
AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdYMMX256RegsMasterBv;
