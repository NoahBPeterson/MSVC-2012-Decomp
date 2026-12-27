// Variables of coffemit.obj that are set when the compiler starts: the state of the object file writer. Neither they nor
// their start-up functions have public names, so both carry their addresses.
#include "startup.h"

template <int Levels, class T> class BTree;
struct tagCOFF_SYM;
struct tagIFILE;
struct tagSTRINGTABLEITEM;
struct _iobuf;

// @ 0x10255f50 exact
AccessControlled<tagSTRINGTABLEITEM *, ValidateNoWorkerWrite> g_103e6fd4;

// @ 0x10255f60 exact
AccessControlled<unsigned char, ValidateNoWorkerWrite> g_103e6fa2;

// @ 0x10255f70 exact
AccessControlled<unsigned long, ValidateNoWorkerWrite> g_103e6fd0;

// @ 0x10255f80 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e6fb0(1);

// @ 0x10255f90 exact
AccessControlled<void (__fastcall *)(int, const unsigned short *, int), ValidateNoWorkerWrite> g_103e6fb8;  // reports an error

// @ 0x10255fa0 exact
AccessControlled<_iobuf *, ValidateNoWorkerWrite> g_103e6fa8;

// @ 0x10255fb0 exact
AccessControlled<unsigned long, ValidateNoWorkerWrite> g_103e6fa4;

// @ 0x10255fc0 exact
AccessControlled<tagIFILE *, ValidateNoWorkerWrite> g_103e6fec;

// @ 0x10255fd0 exact
AccessControlled<tagIFILE *, ValidateNoWorkerWrite> g_103e6ff0;

// @ 0x10255fe0 exact
AccessControlled<void *(__fastcall *)(unsigned), ValidateNoWorkerWrite> g_103e6fb4;  // allocates memory

// @ 0x10255ff0 exact
AccessControlled<unsigned long, ValidateNoWorkerWrite> g_103e6fac;

// @ 0x10256000 exact
AccessControlled<long, ValidateNoWorkerWrite> g_103e6fc0;

// @ 0x10256010 exact
AccessControlled<BTree<10, tagSTRINGTABLEITEM> *, ValidateNoWorkerWrite> g_103e6fcc;  // the long names

// @ 0x10256020 exact
AccessControlled<BTree<10, tagCOFF_SYM> *, ValidateNoWorkerWrite> g_103e6fe4;  // the symbols of the object

// @ 0x10256030 exact
AccessControlled<unsigned short, ValidateNoWorkerWrite> g_103e6fa0;
