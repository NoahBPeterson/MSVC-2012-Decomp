// The switches of the back end: cl.exe passes its own on in these words, and `/d2...` hands one over as it stands. crack_cmd() compares a
// word with the names: # stands for the rest of the word (or the next one), * for anything. substr() then does what the entry says.
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: T value; };

enum SwitchKind {
    SET = 1,                // the variable becomes 1
    CLEAR = 5,              // the variable becomes 0
    WORD = 8,               // the variable gets the value that a word_value has for the word
    STRING = 0x22,          // it points at the text
    LETTERS = 0x23,         // each letter of the text is a switch of its own, by a list of letter
    NUMBER = 0x24,
    LIST_OF = 0x26,         // the text joins a list
    STRING_ONCE = 0x27      // STRING, and an error the second time
};

struct cmdtab {
    const wchar_t *name;
    void *target;
    unsigned char result;   // what crack_cmd returns; 6: a file name
    unsigned char kind;
};
struct letter {
    int ch;
    int kind;
    void *target;
};
struct word_value {
    const wchar_t *name;
    int kind;
    void *target;
    int value;
};
struct LIST { void *head; };

extern AccessControlled<int, ValidateNoWorkerWrite> ASynchronous_EH, AllowCompatibleILVersions, AnsiFlg,
    BGIChecks, CilToObjPass, CodeBasedStrings, CodeInComdat, DontTrapExceptions, DumpAmpShaderInfo, ECoff,
    EpilogUnwind, ErrorReportingNoneFlag, ErrorReportingPromptFlag, ErrorReportingQueueFlag,
    ErrorReportingSendFlag, FHomeParams, FPogoCodeCoverage, FPogoDiagnose, FPogoKmode, FPogoNoDllMainCallback,
    FPogoNoShare, FPogoNotOptEditedFunc, FPogoNtoskrnl, FPogoOptDeadFunc, FPogoRelax, FPogoSafeMode,
    FWvmAmbientManaged, FWvmSIAuthor, FWvmWinCE, Fcvtcil, ForceFuncAlign, ForceVC6Debug, FrameChain,
    GenApplication, GenDll, GenFiber, GoptLoopOptimizeThreshold, HaveOpenMP, InitialAppDomain, InlCRMaxUsr,
    InlCodeAddrArgSpeedWeightUsr, InlConstArgSpeedWeightUsr, InlDataAddrArgSpeedWeightUsr, InlDenomUsr,
    InlFewCallSizeAdjUsr, InlFoldCmpSpeedWeightUsr, InlFoldInLoopCmpSpeedWeightUsr,
    InlInlinedPureFunctionWeightUsr, InlLoopDenomUsr, InlMaxLoopSizeAllowedUsr, InlNewInnerLoopDenomUsr,
    InlNewInnerLoopNumerUsr, InlNewLoopWeightingUsr, InlNewOuterLoopDenomUsr, InlNewOuterLoopNumerUsr,
    InlNoBranchSizeAdjUsr, InlNumLinesDbgLimitUsr, InlOneCallSizeAdj1Usr, InlOneCallSizeAdj2Usr,
    InlOneCallSizeAdj3Usr, InlOneCallSizeAdj4Usr, InlSizeLimitUsr, InlSpeedLimitUsr, InlUserInlineSizeAdjUsr,
    InlineLog, InliningVolume, Intsize, LayoutCacheLineSize, LayoutPageSize, LibD, LibDd, LibL, LibLd, LibSrchFlg,
    LibT, LibTd, Loopopt_flag, MSILDebug, MSILOptSize, MSILOptSpeed, Msdos, NoDataSort, NoMTDependencies,
    NoNativeMetadata, NoPrefetch, NoTypeOpt, NoWinRTOpts, OptCodeDebugOff, OptCodeDebugOn, OptRef, PogoDataLayout,
    PogoInlineSpeedSizeRatio, PogoInlineThreshold, PogoNoMDSThunks, PogoPagePacker, PogoSpeedThreshold, RTC_GZFlag,
    ScheduleData, SearchAltPathForScope, Self_build, Synchronous_EH, TargetWinRT, TypedIL, UseCands, UseLinScan,
    UseNewColor, UseOldHandlers, WinMDOnly, Wrn4715, Wrn4786;
extern AccessControlled<long, ValidateNoWorkerWrite> DataThreshold, StackThreshold;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> WorkerThreadCount;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> Basename, CluiPath, DiagnosticMutexHandleName,
    MnUnmRatioFileName, Obj_name, PDBName, PogoLogFilename, TypeOptCfgFileName;
extern AccessControlled<unsigned, ValidateNoWorkerWrite> DataSortHigh, DataSortLow, Debug_stackfill, ExtNamLen,
    InlLimitCount, InlLimitFuncId, LTCGSpeculativeInliningMaxCalleeInstructions, MTSchedLimit;
extern LIST CIl_List;
extern unsigned short *g_102fa364;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e815c;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e8158;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e8154;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e8150;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e814c;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e8148;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e8134;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e8130;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e812c;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e8128;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e8124;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e8120;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e8108;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e8104;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e8100;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80fc;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80f8;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e80f4;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e80f0;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e80ec;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80e8;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80e4;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80e0;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80dc;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80d8;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80d4;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80d0;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80cc;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80c8;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80c0;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80bc;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80b4;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80b0;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80ac;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80a8;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80a4;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80a0;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e809c;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e8098;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e8094;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e8090;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e808c;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e8088;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e8084;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e8080;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e807c;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e8078;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e8074;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e8070;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e8044;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e8040;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e803c;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e8038;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e8034;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e8030;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e801c;
extern letter g_102f97c8[19], g_102f98b0[7];
extern word_value g_102f9904[2];
extern cmdtab g_102f9928[188];

// -G
// @ 0x102f97c8 data
letter g_102f97c8[19] = {
    { 'h', SET, &g_103e80d8.value },
    { 'H', SET, &g_103e80dc.value },
    { '1', NUMBER, &g_103e8150.value },
    { '2', NUMBER, &g_103e8150.value },
    { '3', NUMBER, &g_103e8150.value },
    { '3', NUMBER, &g_103e8158.value },
    { '4', NUMBER, &g_103e8158.value },
    { '5', NUMBER, &g_103e8158.value },
    { '6', NUMBER, &g_103e8158.value },
    { '7', NUMBER, &g_103e8158.value },
    { '8', NUMBER, &g_103e8158.value },
    { 'y', SET, &CodeInComdat },
    { 'A', SET, &GenApplication },
    { 'D', SET, &GenDll },
    { 'T', SET, &GenFiber },
    { 'S', SET, &g_103e80d0.value },
    { 'Z', SET, &RTC_GZFlag },
    { 'X', SET, &Synchronous_EH },
    { 0 },
};

// -W
// @ 0x102f98b0 data
letter g_102f98b0[7] = {
    { '0', NUMBER, &g_103e80e8.value },
    { '1', NUMBER, &g_103e80e8.value },
    { '2', NUMBER, &g_103e80e8.value },
    { '3', NUMBER, &g_103e80e8.value },
    { '4', NUMBER, &g_103e80e8.value },
    { 'X', SET, &g_103e80e0.value },
    { 0 },
};

// -arch: the last field is an ISA_AVAILABILITY. No entry ends this list: only these two words get here.
// @ 0x102f9904 data
word_value g_102f9904[2] = {
    { L"SSE42", WORD, &g_103e80b0.value, 5 },
    { L"AVX", WORD, &g_103e80b0.value, 7 },
};

// @ 0x102f9928 data
cmdtab g_102f9928[188] = {
    { L"-AllowCompatibleILVersions", &AllowCompatibleILVersions, 1, SET },
    { L"-bigobj", &ECoff, 1, SET },
    { L"-guard#", &BGIChecks, 1, NUMBER },
    { L"-cbstring", &CodeBasedStrings, 1, SET },
    { L"-Gs#", &StackThreshold, 1, NUMBER },
    { L"-Gt#", &DataThreshold, 1, NUMBER },
    { L"-Gil", &g_103e8124.value, 1, SET },
    { L"-Gmanaged", &FWvmAmbientManaged, 1, SET },
    { L"-clrpure", &g_103e8120.value, 1, SET },
    { L"-clrsafe", &g_103e8128.value, 1, SET },
    { L"-clrinitlocals", &g_103e812c.value, 1, SET },
    { L"-cef", &FWvmWinCE, 1, SET },
    { L"-SIAuthor", &FWvmSIAuthor, 1, SET },
    { L"-cvtcil", &Fcvtcil, 1, SET },
    { L"-stkfill#", &Debug_stackfill, 1, NUMBER },
    { L"-fastcap", &g_103e8084.value, 1, SET },
    { L"-framechain", &FrameChain, 1, SET },
    { L"-Wall", &g_103e80e4.value, 1, SET },
    { L"-G#", g_102f97c8, 1, LETTERS },
    { L"-W#", g_102f98b0, 1, LETTERS },
    { L"-db#", &g_103e8104.value, 1, STRING },
    { L"-off#", &g_103e8108.value, 1, STRING },
    { L"-ef#", &g_102fa364, 1, STRING },
    { L"-f#", &g_103e80ec.value, 1, STRING },
    { L"-Fd#", &PDBName, 1, STRING },
    { L"-kernel", &g_103e8154.value, 1, SET },
    { L"-isize#", &Intsize, 1, NUMBER },
    { L"-il#", &Basename, 1, STRING },
    { L"-inlS#", &InlSizeLimitUsr, 1, NUMBER },
    { L"-inlT#", &InlSpeedLimitUsr, 1, NUMBER },
    { L"-inlfcsw#", &InlFoldCmpSpeedWeightUsr, 1, NUMBER },
    { L"-inlflcsw#", &InlFoldInLoopCmpSpeedWeightUsr, 1, NUMBER },
    { L"-inlld#", &InlLoopDenomUsr, 1, NUMBER },
    { L"-inld#", &InlDenomUsr, 1, NUMBER },
    { L"-inlniln#", &InlNewInnerLoopNumerUsr, 1, NUMBER },
    { L"-inlnild#", &InlNewInnerLoopDenomUsr, 1, NUMBER },
    { L"-inlnoln#", &InlNewOuterLoopNumerUsr, 1, NUMBER },
    { L"-inlnold#", &InlNewOuterLoopDenomUsr, 1, NUMBER },
    { L"-inlnobr#", &InlNoBranchSizeAdjUsr, 1, NUMBER },
    { L"-inlnlw", &InlNewLoopWeightingUsr, 1, SET },
    { L"-inlocsa1#", &InlOneCallSizeAdj1Usr, 1, NUMBER },
    { L"-inlocsa2#", &InlOneCallSizeAdj2Usr, 1, NUMBER },
    { L"-inlocsa3#", &InlOneCallSizeAdj3Usr, 1, NUMBER },
    { L"-inlocsa4#", &InlOneCallSizeAdj4Usr, 1, NUMBER },
    { L"-inlcrmax#", &InlCRMaxUsr, 1, NUMBER },
    { L"-inlfcsa#", &InlFewCallSizeAdjUsr, 1, NUMBER },
    { L"-inluserinl#", &InlUserInlineSizeAdjUsr, 1, NUMBER },
    { L"-inlmlsa#", &InlMaxLoopSizeAllowedUsr, 1, NUMBER },
    { L"-inlcsw#", &InlConstArgSpeedWeightUsr, 1, NUMBER },
    { L"-inlcasw#", &InlCodeAddrArgSpeedWeightUsr, 1, NUMBER },
    { L"-inldasw#", &InlDataAddrArgSpeedWeightUsr, 1, NUMBER },
    { L"-inlipfw#", &InlInlinedPureFunctionWeightUsr, 1, NUMBER },
    { L"-inlLnDbg#", &InlNumLinesDbgLimitUsr, 1, NUMBER },
    { L"-inlinelog", &InlineLog, 1, SET },
    { L"-inlLimitFuncId#", &InlLimitFuncId, 1, NUMBER },
    { L"-inlLimitCount#", &InlLimitCount, 1, NUMBER },
    { L"-vol#", &InliningVolume, 1, NUMBER },
    { L"-EHs", &Synchronous_EH, 1, SET },
    { L"-EHa", &ASynchronous_EH, 1, SET },
    { L"-Loop#", &GoptLoopOptimizeThreshold, 1, NUMBER },
    { L"-loopopt", &Loopopt_flag, 1, SET },
    { L"-useoldhandlers", &UseOldHandlers, 1, SET },
    { L"-MLd", &LibLd, 1, SET },
    { L"-MDd", &LibDd, 1, SET },
    { L"-MTd", &LibTd, 1, SET },
    { L"-ML", &LibL, 1, SET },
    { L"-MD", &LibD, 1, SET },
    { L"-MT", &LibT, 1, SET },
    { L"-msilDebug", &MSILDebug, 1, SET },
    { L"-size", &MSILOptSize, 1, SET },
    { L"-speed", &MSILOptSpeed, 1, SET },
    { L"-ehopt", &g_103e8100.value, 1, CLEAR },
    { L"-noehopt", &g_103e8100.value, 1, SET },
    { L"-newcolor", &UseNewColor, 1, SET },
    { L"-newcolor-", &UseNewColor, 1, CLEAR },
    { L"-cands", &UseCands, 1, SET },
    { L"-linscan", &UseLinScan, 1, SET },
    { L"-nolock", &g_103e8148.value, 1, SET },
    { L"-nowinrtopts", &NoWinRTOpts, 1, SET },
    { L"-nodatasort", &NoDataSort, 1, SET },
    { L"-dshigh#", &DataSortHigh, 1, NUMBER },
    { L"-dslow#", &DataSortLow, 1, NUMBER },
    { L"-Fl#", &CIl_List, 1, LIST_OF },
    { L"-ltcg", &CilToObjPass, 1, SET },
    { L"-optref", &OptRef, 1, SET },
    { L"-pchmap#", &g_103e801c.value, 1, STRING },
    { L"-winmdonly", &WinMDOnly, 1, SET },
    { L"-FAf", &g_103e80fc.value, 1, SET },
    { L"-FAF", &g_103e80fc.value, 1, SET },
    { L"-FA#", &g_103e80f0.value, 1, STRING },
    { L"-Fa#", &g_103e80f4.value, 1, STRING },
    { L"-Fs#", &g_102fa364, 1, STRING },
    { L"-Bd", &DontTrapExceptions, 1, SET },
    { L"-Brepro", &Self_build, 1, SET },
    { L"-Zi", &g_103e80c8.value, 1, SET },
    { L"-Z7", &g_103e80cc.value, 1, SET },
    { L"-Za", &AnsiFlg, 1, SET },
    { L"-Zl", &LibSrchFlg, 1, CLEAR },
    { L"-Zvc6", &ForceVC6Debug, 1, SET },
    { L"-Zo-", &OptCodeDebugOff, 1, SET },
    { L"-Zi+", &OptCodeDebugOn, 1, SET },
    { L"-H#", &ExtNamLen, 1, NUMBER },
    { L"-Fo#", &Obj_name, 1, STRING },
    { L"-dos", &Msdos, 1, SET },
    { L"-S", &g_103e80f8.value, 1, SET },
    { L"-nowarn4715", &Wrn4715, 1, CLEAR },
    { L"-nowarn4786", &Wrn4786, 1, CLEAR },
    { L"-ZW", &TargetWinRT, 1, SET },
    { L"-ZW:nometadata", &NoNativeMetadata, 1, SET },
    { L"-omp", &HaveOpenMP, 1, SET },
    { L"-PogoRelax", &FPogoRelax, 1, SET },
    { L"-pinth#", &PogoInlineThreshold, 1, NUMBER },
    { L"-pinssr#", &PogoInlineSpeedSizeRatio, 1, NUMBER },
    { L"-pspeed#", &PogoSpeedThreshold, 1, NUMBER },
    { L"-pgi#", &g_103e8038.value, 1, STRING },
    { L"-pgo#", &g_103e803c.value, 1, STRING },
    { L"-pgu#", &g_103e8044.value, 1, STRING },
    { L"-pi#", &g_103e8038.value, 1, STRING },
    { L"-po#", &g_103e803c.value, 1, STRING },
    { L"-pv#", &g_103e8040.value, 1, STRING },
    { L"-Fg#", &PogoLogFilename, 1, STRING },
    { L"-pagepackeroff", &PogoPagePacker, 1, CLEAR },
    { L"-pagesize#", &LayoutPageSize, 1, NUMBER },
    { L"-clinesize#", &LayoutCacheLineSize, 1, NUMBER },
    { L"-datalayoutoff", &PogoDataLayout, 1, CLEAR },
    { L"-callcap", &g_103e8080.value, 1, SET },
    { L"-cap", &g_103e807c.value, 1, SET },
    { L"-Qimprecise_fwaits", &g_103e8070.value, 1, SET },
    { L"-Qfast_transcendentals", &g_103e8074.value, 1, SET },
    { L"-Qsafe_fp_loads", &g_103e8078.value, 1, SET },
    { L"-archSSE42", g_102f9904, 1, WORD },
    { L"-archAVX", g_102f9904, 1, WORD },
    { L"-atom", &g_103e814c.value, 1, SET },
    { L"-NoPrefetch", &NoPrefetch, 1, SET },
    { L"-NoLUR", &g_103e8088.value, 1, SET },
    { L"-initialAppDomain", &InitialAppDomain, 1, SET },
    { L"-Ob#", &g_103e80bc.value, 1, NUMBER },
    { L"-Og", &g_103e80c0.value, 1, SET },
    { L"-hotpatch", &g_103e80a8.value, 1, SET },
    { L"-MakeHotPatch", &g_103e80ac.value, 1, SET },
    { L"-home", &FHomeParams, 1, SET },
    { L"-doforcealign", &g_103e80b4.value, 1, SET },
    { L"-AlignFuncs", &ForceFuncAlign, 1, SET },
    { L"-PogoCodeCoverage", &FPogoCodeCoverage, 1, SET },
    { L"-PogoNtoskrnl", &FPogoNtoskrnl, 1, SET },
    { L"-PogoKmode", &FPogoKmode, 1, SET },
    { L"-PogoNoShare", &FPogoNoShare, 1, SET },
    { L"-PogoNoThunks", &PogoNoMDSThunks, 1, SET },
    { L"-PogoSafeMode", &FPogoSafeMode, 1, SET },
    { L"-PogoOptDeadFunc", &FPogoOptDeadFunc, 1, SET },
    { L"-PogoNotOptEditedFunc", &FPogoNotOptEditedFunc, 1, SET },
    { L"-PogoNoDllMainCallback", &FPogoNoDllMainCallback, 1, SET },
    { L"-PogoDiagnose", &FPogoDiagnose, 1, SET },
    { L"-errorreport:queue", &ErrorReportingQueueFlag, 1, SET },
    { L"-errorreport:prompt", &ErrorReportingPromptFlag, 1, SET },
    { L"-errorreport:send", &ErrorReportingSendFlag, 1, SET },
    { L"-errorreport:none", &ErrorReportingNoneFlag, 1, SET },
    { L"-MPdiagMutex", &DiagnosticMutexHandleName, 1, STRING },
    { L"-searchAltPathForScope", &SearchAltPathForScope, 1, SET },
    { L"-mnunmrf#", &MnUnmRatioFileName, 1, STRING },
    { L"-UI#", &CluiPath, 1, STRING },
    { L"-schdat#", &ScheduleData, 1, NUMBER },
    { L"-Yc", &g_103e8130.value, 1, SET },
    { L"-Y-", &g_103e8134.value, 1, SET },
    { L"-typedil", &TypedIL, 1, SET },
    { L"-notypeopt", &NoTypeOpt, 1, SET },
    { L"-typeoptcfg#", &TypeOptCfgFileName, 1, STRING },
    { L"-siltcginstrs#", &LTCGSpeculativeInliningMaxCalleeInstructions, 1, NUMBER },
    { L"-iso_volatile", &g_103e80a4.value, 1, CLEAR },
    { L"-iso_volatile-", &g_103e80a4.value, 1, SET },
    { L"-memoryBarriers", &g_103e80a4.value, 1, SET },
    { L"-threads#", &WorkerThreadCount, 1, NUMBER },
    { L"-nomtdeps", &NoMTDependencies, 1, SET },
    { L"-mtschedlimit#", &MTSchedLimit, 1, NUMBER },
    { L"-cgsummary", &g_103e815c.value, 1, SET },
    { L"\"-pdbmap#", &g_103e8030.value, 1, STRING },
    { L"-epilogunwind", &EpilogUnwind, 1, SET },
    { L"-Qvec-", &g_103e808c.value, 1, SET },
    { L"-Qvec-report:#", &g_103e8090.value, 1, NUMBER },
    { L"-Qvec-sse2only", &g_103e8094.value, 1, SET },
    { L"-Qvec-mathlib-", &g_103e8098.value, 1, SET },
    { L"-Qpar", &g_103e809c.value, 1, SET },
    { L"-Qpar-report:#", &g_103e80a0.value, 1, NUMBER },
    { L"-sdlMode", &g_103e80d4.value, 1, SET },
    { L"\"-winmdmap#", &g_103e8034.value, 1, STRING },
    { L"-AmpShaderInformation", &DumpAmpShaderInfo, 1, SET },
    { L"*", &g_102fa364, 6, STRING },
    { 0 },
};
