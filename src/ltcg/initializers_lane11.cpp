// build: /O2
// Global initialisers from ltcg.obj, compiled for speed (mov, not and, stores the zero).
// The functions carry their addresses.
#include "startup.h"

struct CilSection;
struct DiffSizeNode;
struct tagOBJMAPLIST;

// @ 0x10283f40 exact
AccessControlled<DiffSizeNode *, ValidateNoWorkerWrite> g_103e7f68;

// @ 0x10283f50 exact
AccessControlled<char *, ValidateNoWorkerWrite> g_103e7f88;

// @ 0x10283f60 exact
AccessControlled<unsigned long, ValidateNoWorkerWrite> LtcgModuleCount;

// @ 0x10283f70 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e7f8c;

// @ 0x10283f80 exact
AccessControlled<unsigned char, ValidateNoWorkerWrite> ModuleGeneratesCode;

// @ 0x10283f90 exact
AccessControlled<unsigned __int64, ValidateNoWorkerWrite> g_103e7f78;

// @ 0x10283fb0 exact
AccessControlled<tagOBJMAPLIST *, ValidateNoWorkerWrite> g_103e7f94;

// @ 0x10283fc0 exact
AccessControlled<tagOBJMAPLIST *, ValidateNoWorkerWrite> g_103e7f98;

// @ 0x10283fd0 exact
AccessControlled<CilSection *, ValidateNoWorkerWrite> g_103e7f90;

// @ 0x10283fe0 exact
AccessControlled<unsigned __int64, ValidateNoWorkerWrite> g_103e7f80;

// @ 0x10284000 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e7f74;

// @ 0x10284010 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e7fb0;

// @ 0x10284020 exact
AccessControlled<unsigned, ValidateNoWorkerWrite> g_103e7fac;
