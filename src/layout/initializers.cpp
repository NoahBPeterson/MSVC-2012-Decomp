// One-word global initialisers from layout.obj: each sets the wrapped global it names. The
// functions have no public names and carry their addresses; the globals have theirs.
#include "startup.h"

struct tagLOGGRAPH;

// @ 0x10296040 exact
AccessControlled<int, ValidateNoWorkerWrite> LayoutCacheLineSize(0x100);

// @ 0x10296050 exact
AccessControlled<int, ValidateNoWorkerWrite> LayoutPageSize(0x2000);

// @ 0x10296060 exact
AccessControlled<tagLOGGRAPH *, ValidateNoWorkerWrite> LogGraph;

// @ 0x10296070 exact
AccessControlled<int, ValidateNoWorkerWrite> PogoDataLayout(1);

// @ 0x10296080 exact
AccessControlled<int, ValidateNoWorkerWrite> PogoPagePacker(1);
