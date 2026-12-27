// Start-up initialisers: each sets one constant of the object file.
#include "startup.h"

// Volatile: the original stores the zero with mov, not and.

// @ 0x102967b0 exact
AccessControlled<unsigned, ValidateNoWorkerWrite> NextDFSNumber(1);

// @ 0x102967c0 exact
TupleType g_103fa4f0(TY_9, 0);

// @ 0x102967d0 exact
TupleType g_103fa544(TY_A, 2);

// @ 0x102967e0 exact
TupleType g_103fa50c(TY_B, 0);

// @ 0x102967f0 exact
TupleType g_103fa4cc(TY_FLOAT, 4);

// @ 0x10296800 exact
TupleType g_103fa53c(TY_FLOAT, 8);

// @ 0x10296810 exact
TupleType g_103fa548(TY_FLOAT, 10);

// @ 0x10296820 exact
TupleType g_103fa4ec(TY_7, 0);

// @ 0x10296830 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103fa4b0;

// @ 0x10296840 exact
TupleType g_103fa540(TY_SIGNED, 2);

// @ 0x10296850 exact
TupleType g_103fa4ac(TY_SIGNED, 3);

// @ 0x10296860 exact
TupleType g_103fa51c(TY_SIGNED, 4);

// @ 0x10296870 exact
TupleType g_103fa4e4(TY_SIGNED, 6);

// @ 0x10296880 exact
TupleType g_103fa4dc(TY_SIGNED, 8);

// @ 0x10296a50 exact
TupleType g_103fa534(TY_VECTOR_INT, 32);
