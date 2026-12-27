// The heuristics that guess where a branch goes when there is no profile, after Ball and Larus, "Branch Prediction for Free", with the
// share of cases in which each is right (Wu and Larus, "Static Branch Frequency and Program Profile Analysis"). BpBlockProbabilities
// combines those that apply.
struct tagBLOCK;
typedef int (__fastcall *Heuristic)(tagBLOCK *, tagBLOCK *, tagBLOCK *);

struct BPheuristic {
    double probability;
    Heuristic fn;
    unsigned __int64 mask;          // what a block remembers about the heuristics that applied to it
    const char *name;
};

int BpLoopBranchHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *),
    BpRareCallHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *),
    BpLoopHeaderHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *),
    BpPointerHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *), BpCallHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *),
    BpOpcodeHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *), BpLoopExitHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *),
    BpReturnHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *), BpGuardHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *),
    BpStoreHeuristic(tagBLOCK *, tagBLOCK *, tagBLOCK *);

extern const BPheuristic g_100061b8[10];
extern const char *const g_10005c64[8];

// @ 0x100061b8 data
const BPheuristic g_100061b8[10] = {
    { 0.88, BpLoopBranchHeuristic, 0x1, "LBH" },
    { 0.86, BpRareCallHeuristic, 0x200, "RCH" },
    { 0.75, BpLoopHeaderHeuristic, 0x80, "LHH" },
    { 0.75, BpPointerHeuristic, 0x2, "PH" },
    { 0.64, BpCallHeuristic, 0x4, "CH" },
    { 0.71, BpOpcodeHeuristic, 0x8, "OH" },
    { 0.8, BpLoopExitHeuristic, 0x10, "LEH" },
    { 0.69, BpReturnHeuristic, 0x20, "RH" },
    { 0.62, BpGuardHeuristic, 0x100, "GH" },
    { 0.55, BpStoreHeuristic, 0x40, "SH" },
};

// A call to a function with one of these in its name is rare (BpIsRareCall).
// @ 0x10005c64 data
const char *const g_10005c64[8] = {
    "print", "fputs", "fail", "error", "exit", "exception", "longjmp", "fatal",
};
