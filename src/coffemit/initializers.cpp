// One-word global initialisers from coffemit.obj. Only CoffTmpFile has a public name; the
// other globals carry their addresses.
#include "startup.h"

struct _iobuf;
struct tagIFILE;

extern rwlock *global_symtab_lock;

template <int Bits, class T> class BTree;
struct tagCOFF_PHYSSECT;
struct tagCOFF_VIRTSECT;

// @ 0x10256040 exact
AccessControlled<unsigned long (__fastcall *)(), ValidateNoWorkerWrite> g_103e6fbc;

// @ 0x10256050 exact
LockedAccess<unsigned short *, global_symtab_lock> CoffTmpFile;

// @ 0x10256060 exact
AccessControlled<unsigned, ValidateNoWorkerWrite> g_103e6ff4;

// @ 0x10256070 exact
AccessControlled<_iobuf *, ValidateNoWorkerWrite> g_103e6ff8;

// @ 0x10256080 exact
AccessControlled<unsigned, ValidateNoWorkerWrite> g_103e6fe8;

// @ 0x10256090 exact
AccessControlled<tagIFILE *, ValidateNoWorkerWrite> g_103e6fc8;

// @ 0x102560a0 exact
AccessControlled<unsigned, ValidateNoWorkerWrite> g_103e6fc4;

// @ 0x102560b0 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e6fd8;

// @ 0x102560c0 exact
AccessControlled<BTree<10, tagCOFF_PHYSSECT> *, ValidateNoWorkerWrite> g_103e6fe0;

// @ 0x102560f0 exact
AccessControlled<BTree<10, tagCOFF_VIRTSECT> *, ValidateNoWorkerWrite> g_103e6fdc;
