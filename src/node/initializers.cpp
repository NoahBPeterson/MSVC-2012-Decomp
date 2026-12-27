// Global initialiser from node.obj. Neither the function nor its global has a
// public name. The global is volatile: that keeps the store a `mov` where size
// would give `and`.
#include "startup.h"

// @ 0x102848f0 exact
TupleType g_103e81d4(TY_NONE, 0);
