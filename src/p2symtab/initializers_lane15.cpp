// One-word global initialisers from p2symtab.obj: each clears the wrapped
// global it names. The functions carry their addresses, and so do the
// globals without public names.
#include "startup.h"

struct tagSYMBOL;
struct tagSYMLIST;
struct tagSYMLISTOFKEYS;
struct tagIMPORT;

// @ 0x10284ad0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103ea448;

// @ 0x10284ae0 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> GlobTypedefList;

// @ 0x10284b10 exact
AccessControlled<tagIMPORT *, ValidateNoWorkerWrite> g_103ea494;

// @ 0x10284b20 exact
AccessControlled<tagIMPORT *, ValidateNoWorkerWrite> g_103ea490;

// @ 0x10284b30 exact
AccessControlled<tagSYMLISTOFKEYS *, ValidateNoWorkerAccess> InitRefFreeList;

// @ 0x10284b40 exact
AccessControlled<tagSYMLISTOFKEYS *, ValidateNoWorkerAccess> InitRefList;

// @ 0x10284b50 exact
AccessControlled<tagSYMLIST *, ValidateNoWorkerWrite> g_103e821c;

// @ 0x10284b60 exact
InterlockedCounter<unsigned long> Key;

// @ 0x10284b70 exact
AccessControlled<int, ValidateNoWorkerWrite> LinenumbersAre32bit;

// @ 0x10284b80 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103ea438;

// @ 0x10284b90 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103ea440;

// @ 0x10284ba0 exact
AccessControlled<int, ValidateNoWorkerWrite> LongTypeIndex;

// @ 0x10284bb0 exact
AccessControlled<int, ValidateNoWorkerWrite> NoExtraOPextractOnOPmfunc;
