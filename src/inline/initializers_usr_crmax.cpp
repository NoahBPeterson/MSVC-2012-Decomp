// Initialisers of the user-tunable inline heuristics InlCRMaxUsr to InlLifeTimesUnknownMaxUsr, all 0 at the start
// (InlInitUsrSetting in settings.cpp copies them). The functions have no public names, so they carry their addresses.
// The volatile member gives the original's `mov [mem], 0`; without it /O1 makes `and [mem], 0`.
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: volatile T value; };
typedef AccessControlled<int, ValidateNoWorkerWrite> Setting;

extern Setting InlCRMaxUsr;
extern Setting InlCodeAddrArgSpeedWeightUsr;
extern Setting InlConstArgSpeedWeightUsr;
extern Setting InlDataAddrArgSpeedWeightUsr;
extern Setting InlDenomUsr;
extern Setting InlFewCallSizeAdjUsr;
extern Setting InlFoldCmpSpeedWeightUsr;
extern Setting InlFoldInLoopCmpSpeedWeightUsr;
extern Setting InlInlinedPureFunctionWeightUsr;
extern Setting InlLifeTimesCriticalUsr;
extern Setting InlLifeTimesFactor2Usr;
extern Setting InlLifeTimesFactorUsr;
extern Setting InlLifeTimesMonsterDenomUsr;
extern Setting InlLifeTimesUnknownMaxUsr;

// @ 0x102570c0 exact
void sub_102570c0()
{
    InlCRMaxUsr.value = 0;
}

// @ 0x102570d0 exact
void sub_102570d0()
{
    InlCodeAddrArgSpeedWeightUsr.value = 0;
}

// @ 0x102570e0 exact
void sub_102570e0()
{
    InlConstArgSpeedWeightUsr.value = 0;
}

// @ 0x102570f0 exact
void sub_102570f0()
{
    InlDataAddrArgSpeedWeightUsr.value = 0;
}

// @ 0x10257100 exact
void sub_10257100()
{
    InlDenomUsr.value = 0;
}

// @ 0x10257110 exact
void sub_10257110()
{
    InlFewCallSizeAdjUsr.value = 0;
}

// @ 0x10257120 exact
void sub_10257120()
{
    InlFoldCmpSpeedWeightUsr.value = 0;
}

// @ 0x10257130 exact
void sub_10257130()
{
    InlFoldInLoopCmpSpeedWeightUsr.value = 0;
}

// @ 0x10257140 exact
void sub_10257140()
{
    InlInlinedPureFunctionWeightUsr.value = 0;
}

// @ 0x10257150 exact
void sub_10257150()
{
    InlLifeTimesCriticalUsr.value = 0;
}

// @ 0x10257160 exact
void sub_10257160()
{
    InlLifeTimesFactor2Usr.value = 0;
}

// @ 0x10257170 exact
void sub_10257170()
{
    InlLifeTimesFactorUsr.value = 0;
}

// @ 0x10257180 exact
void sub_10257180()
{
    InlLifeTimesMonsterDenomUsr.value = 0;
}

// @ 0x10257190 exact
void sub_10257190()
{
    InlLifeTimesUnknownMaxUsr.value = 0;
}
