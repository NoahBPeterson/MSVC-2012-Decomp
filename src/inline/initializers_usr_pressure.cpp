// Initialisers of the user-tunable inline heuristics InlOneCallSizeAdj4Usr to InlUserInlineSizeAdjUsr and of
// InlineLog, all 0 at the start, and of inline.obj's own copy of a tuple type.
// The functions have no public names, so they carry their addresses.
// The volatile member gives the original's `mov [mem], 0`; without it /O1 makes `and [mem], 0`.
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: volatile T value; };
typedef AccessControlled<int, ValidateNoWorkerWrite> Setting;
class TupleType { public: unsigned bits; }; // bits 0..11: the size, 12..16: the base type

extern Setting InlOneCallSizeAdj4Usr;
extern Setting InlRPCriticalUsr;
extern Setting InlRPFactor2Usr;
extern Setting InlRPFactorUsr;
extern Setting InlRPInline2GloboptAdjUsr;
extern Setting InlRPInline2GloboptLoopAdjUsr;
extern Setting InlRPMonsterDenomUsr;
extern Setting InlRPNonLeafCalleeAdjUsr;
extern Setting InlRPUnknownHighUsr;
extern Setting InlSizeLimitUsr;
extern Setting InlSpeedLimitUsr;
extern Setting InlUserInlineSizeAdjUsr;
extern Setting InlineLog;
extern TupleType g_103e7a80; // base type 1, 4 bytes

// @ 0x10257280 exact
void sub_10257280()
{
    InlOneCallSizeAdj4Usr.value = 0;
}

// @ 0x10257290 exact
void sub_10257290()
{
    InlRPCriticalUsr.value = 0;
}

// @ 0x102572a0 exact
void sub_102572a0()
{
    InlRPFactor2Usr.value = 0;
}

// @ 0x102572b0 exact
void sub_102572b0()
{
    InlRPFactorUsr.value = 0;
}

// @ 0x102572c0 exact
void sub_102572c0()
{
    InlRPInline2GloboptAdjUsr.value = 0;
}

// @ 0x102572d0 exact
void sub_102572d0()
{
    InlRPInline2GloboptLoopAdjUsr.value = 0;
}

// @ 0x102572e0 exact
void sub_102572e0()
{
    InlRPMonsterDenomUsr.value = 0;
}

// @ 0x102572f0 exact
void sub_102572f0()
{
    InlRPNonLeafCalleeAdjUsr.value = 0;
}

// @ 0x10257300 exact
void sub_10257300()
{
    InlRPUnknownHighUsr.value = 0;
}

// @ 0x10257310 exact
void sub_10257310()
{
    InlSizeLimitUsr.value = 0;
}

// @ 0x10257320 exact
void sub_10257320()
{
    InlSpeedLimitUsr.value = 0;
}

// @ 0x10257330 exact
void sub_10257330()
{
    InlUserInlineSizeAdjUsr.value = 0;
}

// @ 0x10257340 exact
void sub_10257340()
{
    InlineLog.value = 0;
}

// @ 0x10257350 exact
void sub_10257350()
{
    g_103e7a80.bits = 0x1004;
}
