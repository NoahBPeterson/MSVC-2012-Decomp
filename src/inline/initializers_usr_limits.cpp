// Initialisers of the inline limits InlLimitCount and InlLimitFuncId and of the user-tunable inline heuristics
// InlLoopDenomUsr to InlOneCallSizeAdj3Usr, all 0 at the start (InlInitUsrSetting in settings.cpp copies the latter).
// The functions have no public names, so they carry their addresses.
// The volatile member gives the original's `mov [mem], 0`; without it /O1 makes `and [mem], 0`.
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: volatile T value; };
typedef AccessControlled<int, ValidateNoWorkerWrite> Setting;
typedef AccessControlled<unsigned int, ValidateNoWorkerWrite> Limit;

extern Limit InlLimitCount;
extern Limit InlLimitFuncId;
extern Setting InlLoopDenomUsr;
extern Setting InlMaxLoopSizeAllowedUsr;
extern Setting InlNewInnerLoopDenomUsr;
extern Setting InlNewInnerLoopNumerUsr;
extern Setting InlNewLoopWeightingUsr;
extern Setting InlNewOuterLoopDenomUsr;
extern Setting InlNewOuterLoopNumerUsr;
extern Setting InlNoBranchSizeAdjUsr;
extern Setting InlNumLinesDbgLimitUsr;
extern Setting InlOneCallSizeAdj1Usr;
extern Setting InlOneCallSizeAdj2Usr;
extern Setting InlOneCallSizeAdj3Usr;

// @ 0x102571a0 exact
void sub_102571a0()
{
    InlLimitCount.value = 0;
}

// @ 0x102571b0 exact
void sub_102571b0()
{
    InlLimitFuncId.value = 0;
}

// @ 0x102571c0 exact
void sub_102571c0()
{
    InlLoopDenomUsr.value = 0;
}

// @ 0x102571d0 exact
void sub_102571d0()
{
    InlMaxLoopSizeAllowedUsr.value = 0;
}

// @ 0x102571e0 exact
void sub_102571e0()
{
    InlNewInnerLoopDenomUsr.value = 0;
}

// @ 0x102571f0 exact
void sub_102571f0()
{
    InlNewInnerLoopNumerUsr.value = 0;
}

// @ 0x10257200 exact
void sub_10257200()
{
    InlNewLoopWeightingUsr.value = 0;
}

// @ 0x10257210 exact
void sub_10257210()
{
    InlNewOuterLoopDenomUsr.value = 0;
}

// @ 0x10257220 exact
void sub_10257220()
{
    InlNewOuterLoopNumerUsr.value = 0;
}

// @ 0x10257230 exact
void sub_10257230()
{
    InlNoBranchSizeAdjUsr.value = 0;
}

// @ 0x10257240 exact
void sub_10257240()
{
    InlNumLinesDbgLimitUsr.value = 0;
}

// @ 0x10257250 exact
void sub_10257250()
{
    InlOneCallSizeAdj1Usr.value = 0;
}

// @ 0x10257260 exact
void sub_10257260()
{
    InlOneCallSizeAdj2Usr.value = 0;
}

// @ 0x10257270 exact
void sub_10257270()
{
    InlOneCallSizeAdj3Usr.value = 0;
}
