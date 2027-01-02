// Profile-guided flow-graph lowering (pogofg.obj).
//
// These functions were not run while the compiler was profiled, so they are
// compiled for size and can in principle be matched byte for byte.  The count
// propagation uses a pair of 32-bit words (low, high) for each 64-bit count and
// a set of parallel arrays in the thread-local profile state.
//
// The bodies below are readable sketches of the algorithms.  None of them has
// been brought to a byte-exact match yet: the register allocation, block order
// and stack layout of the original are driven by the exact source expression
// order, which is not recoverable from the disassembly alone.  Each function
// is left `open` with a note naming what still differs.
#include "pogo_types.h"

void __fastcall PogoFgGatherCallIntrinCounts(tagBLOCK *, Tuple *, tagPROBEINFO *);
int  __fastcall PogoFgFixInfiniteLoops(tagBLOCK *, tagBLOCK *);
void __fastcall PogoFgCreateScaledZeroCounts(tagFUNC *, tagBLOCK *, tagBLOCK *, __int64);

int __fastcall PogoFgFixInfiniteLoops(tagBLOCK *blk, tagBLOCK *last);
void __fastcall PogoFgGatherCallIntrinCounts(tagBLOCK *blk, Tuple *t, tagPROBEINFO *probe);

void __fastcall PogoFgCreateScaledZeroCounts(tagFUNC *func, tagBLOCK *b2, tagBLOCK *b3, __int64 scale);

