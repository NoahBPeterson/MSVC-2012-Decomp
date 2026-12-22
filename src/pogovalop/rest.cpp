// Pogo value-profile optimisation: remaining passes, still being reconstructed.
#include "fleet/pogovalop_s059.h"

struct tagSYMBOL;

// @ 0x1021c090 open other: large jump-table annotation routine with three stack arguments and two allocated 64-bit arrays
void __fastcall PogoSwAnnotateJumpTable(Tuple *t, tagPROBEINFO *a, tagPROBEINFO *b,
                                        long lo, long hi)
{
    (void)t; (void)a; (void)b; (void)lo; (void)hi;
}

// @ 0x1021d4f0 open frame: the original loops over two tuple chains with a saved ecx and a TLS probe lookup
void __fastcall PogoValCopySwitch(Tuple *a, Tuple *b)
{
    (void)a; (void)b;
}

// @ 0x1021cc90 open other: the original builds a case tree from profile data with several helper calls
casenode_st *__fastcall PogoSwUseProfileInfo(tagPOGOVALUEPROBE *probe, Tuple *t)
{
    (void)probe; (void)t;
    return 0;
}

// @ 0x1021cb00 open schedule: the original sorts probe counts with a hand-inlined partition exchange
void __fastcall PogoSwQuickSortCounts(tagPROBEINFO *info, long lo, long hi)
{
    (void)info; (void)lo; (void)hi;
}

// @ 0x1021c980 open other: the original scans a switch tuple and annotates its jump-table cases
void __fastcall PogoSwMarkSwitch(Tuple *t)
{
    (void)t;
}

// @ 0x1021be70 open other: the original prunes redundant value probes from a function
void __fastcall PogoOptimizeValueProbes(tagFUNC *func)
{
    (void)func;
}

// @ 0x1021c7b0 open frame: the original constructs a switch tuple from a case tree with an ebp frame
Tuple *__fastcall PogoSwMakeSwitch(casenode_st *node, Tuple *a, Tuple *b)
{
    (void)node; (void)a; (void)b;
    return 0;
}

// @ 0x1021d6f0 open frame: the original walks probe info arrays with an ebp frame and stack slots
void __fastcall PogoValReadValueCountsEx(tagPROBEINFO **results)
{
    (void)results;
}

// @ 0x1021b040 open other: the original classifies a value probe and annotates the instruction tuple
void __fastcall PogoAnalyzeValueProbe(tagFUNC *func, Tuple *t)
{
    (void)func; (void)t;
}

// @ 0x1021bc30 open other: the original lowers each value probe into a runtime check
void __fastcall PogoLowerValueProbes(tagFUNC *func)
{
    (void)func;
}

// @ 0x1021b9c0 open frame: the original inserts a value check with a large register and stack-argument frame
void __fastcall PogoInsertValueCheck(tagFUNC *func, Tuple *t, tagPROBEINFO *info,
                                     unsigned a, __int64 b, __int64 c, __int64 d)
{
    (void)func; (void)t; (void)info; (void)a; (void)b; (void)c; (void)d;
}

// @ 0x1021ad20 open other: the original analyses a virtual-call probe and its target tuple
void __fastcall PogoAnalyzeVCallProbe(tagFUNC *func, Tuple *t)
{
    (void)func; (void)t;
}

// @ 0x1021c270 open other: the original expands all switch probes of a function with an ebp frame
void __fastcall PogoSwExpandSwitches(tagFUNC *func)
{
    (void)func;
}

// @ 0x1021cde0 open other: the original builds a case tree from a templated profile with a 1796-byte body
casenode_st *__fastcall PogoSwUseTemplatedProfileInfo(tagPOGOVALUEPROBE *probe, Tuple *t)
{
    (void)probe; (void)t;
    return 0;
}
