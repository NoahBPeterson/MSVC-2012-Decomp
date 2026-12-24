// One-word global initialisers from globals.obj: each clears the wrapped
// global it names. The functions carry their addresses; the globals have
// public names.
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};

extern AccessControlled<int, ValidateNoWorkerWrite> ASynchronous_EH;
extern AccessControlled<unsigned char, ValidateNoWorkerWrite> AllModulesSynchronousEH;
extern AccessControlled<unsigned, ValidateNoWorkerWrite> AllocationGranularity;
extern AccessControlled<int, ValidateNoWorkerWrite> AllowCompatibleILVersions;
extern AccessControlled<int, ValidateNoWorkerWrite> AnsiFlg;
class NoValidation {};
struct tagASSEMBLYLIST;
extern AccessControlled<int, ValidateNoWorkerWrite> Argc;
extern AccessControlled<unsigned short **, ValidateNoWorkerWrite> Argv;
extern AccessControlled<tagASSEMBLYLIST *, NoValidation> AssemblyList;
extern AccessControlled<int, ValidateNoWorkerWrite> BGIChecks;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> Basename;
extern unsigned short g_100163bc[];
extern AccessControlled<int, ValidateNoWorkerWrite> CilToObjPass;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> CluiPath;
extern AccessControlled<int, ValidateNoWorkerWrite> CodeBasedStrings;
extern AccessControlled<int, ValidateNoWorkerWrite> CodeInComdat;
extern AccessControlled<int, ValidateNoWorkerWrite> CompFlag;
extern AccessControlled<unsigned, ValidateNoWorkerWrite> Debug_stackfill;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> DiagnosticMutexHandleName;
extern AccessControlled<int, ValidateNoWorkerWrite> DontTrapExceptions;
template <class T> class InterlockedCounter { public: volatile T value; };
extern InterlockedCounter<long> ECGGlobalCallSiteCount;
extern AccessControlled<int, ValidateNoWorkerWrite> ECoff;
struct tagSYMBOL;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;
extern AccessControlled<int, ValidateNoWorkerWrite> EmitIDRefProcSym;
extern AccessControlled<int, ValidateNoWorkerWrite> EntriesHaveBothTIAndID;
extern AccessControlled<int, ValidateNoWorkerWrite> EpilogUnwind;
extern AccessControlled<int, ValidateNoWorkerWrite> ErrorReportingNoneFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> ErrorReportingPromptFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> ErrorReportingQueueFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> ErrorReportingSendFlag;
extern AccessControlled<unsigned, ValidateNoWorkerWrite> ExtNamLen;
class ValidateNoWorkerRead {};
template <class T, class V> class RaceToWrite { public: volatile T value; };
extern RaceToWrite<int, ValidateNoWorkerRead> FAnyGloboptEnabled;
extern AccessControlled<int, ValidateNoWorkerWrite> FDoingCodeGen;
extern AccessControlled<int, ValidateNoWorkerWrite> FHomeParams;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoAnyVirtualCallees;
extern AccessControlled<int, ValidateNoWorkerWrite> Fcvtcil;
extern AccessControlled<int, ValidateNoWorkerWrite> FcvtcilLoadingPch;
extern AccessControlled<int, ValidateNoWorkerWrite> ForceFuncAlign;
extern AccessControlled<int, ValidateNoWorkerWrite> ForceVC6Debug;
extern AccessControlled<int, ValidateNoWorkerWrite> FrameChain;
extern AccessControlled<int, ValidateNoWorkerWrite> GenApplication;
extern AccessControlled<int, ValidateNoWorkerWrite> GenDll;
extern AccessControlled<int, ValidateNoWorkerWrite> GenFiber;
extern AccessControlled<int, ValidateNoWorkerWrite> GoptLoopOptimizeThreshold;
extern AccessControlled<int, ValidateNoWorkerWrite> HaveOpenMP;
extern AccessControlled<unsigned, ValidateNoWorkerWrite> ILMapThreshold;
extern AccessControlled<int, ValidateNoWorkerWrite> InliningVolume;
extern AccessControlled<int, ValidateNoWorkerWrite> Intsize;
extern AccessControlled<int, NoValidation> IsCorModule;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> IsaAvailableSymbol;
extern AccessControlled<unsigned, ValidateNoWorkerWrite> LTCGSpeculativeInliningMaxCalleeInstructions;
extern AccessControlled<int, ValidateNoWorkerWrite> LibD;
extern AccessControlled<int, ValidateNoWorkerWrite> LibDd;
extern AccessControlled<int, ValidateNoWorkerWrite> LibL;
extern AccessControlled<int, ValidateNoWorkerWrite> LibLd;
extern AccessControlled<int, ValidateNoWorkerWrite> LibSrchFlg;
extern AccessControlled<int, ValidateNoWorkerWrite> LibT;
extern AccessControlled<int, ValidateNoWorkerWrite> LibTd;
extern AccessControlled<int, ValidateNoWorkerWrite> Loopopt_flag;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
struct tagMOD { tagMOD(); };
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> LtcgModule;
extern AccessControlled<int, ValidateNoWorkerWrite> MSILLowered;
extern AccessControlled<int, ValidateNoWorkerWrite> MSILLoweredReader;
extern AccessControlled<int, ValidateNoWorkerWrite> MSILOptSize;
extern AccessControlled<int, ValidateNoWorkerWrite> MSILOptSpeed;
extern AccessControlled<unsigned, ValidateNoWorkerWrite> MTSchedLimit;
extern AccessControlled<int, ValidateNoWorkerWrite> MaxInlineeSize;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> MnUnmRatioFileName;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<int, ValidateNoWorkerWrite> Msdos;
extern InterlockedCounter<long> Nerrors;
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern AccessControlled<int, ValidateNoWorkerWrite> NoDataSort;
extern AccessControlled<int, ValidateNoWorkerWrite> NoMTDependencies;
extern AccessControlled<int, ValidateNoWorkerWrite> NoNativeMetadata;
extern AccessControlled<int, ValidateNoWorkerWrite> NoTypeOpt;
extern AccessControlled<int, ValidateNoWorkerWrite> NoWinRTOpts;
class rwlock;
extern rwlock *global_symtab_lock;
template <class T, rwlock *&Lock> class LockedAccess { public: volatile T value; };
extern LockedAccess<int, global_symtab_lock> NumberOfSections;
struct _iobuf;
extern AccessControlled<_iobuf *, ValidateNoWorkerWrite> Obj;
extern AccessControlled<int, ValidateNoWorkerWrite> ObjDirty;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> Obj_name;
extern AccessControlled<unsigned char, ValidateNoWorkerWrite> OneModuleTargetsWinRT;
extern AccessControlled<int, ValidateNoWorkerWrite> OptCodeDebugOff;
extern AccessControlled<int, ValidateNoWorkerWrite> OptCodeDebugOn;
extern AccessControlled<int, ValidateNoWorkerWrite> OptRef;
extern AccessControlled<int, ValidateNoWorkerWrite> P2IsCOM;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> P2_Start_Key;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> PDBName;
extern AccessControlled<int, ValidateNoWorkerWrite> RTC_GZFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> ScheduleData;
extern AccessControlled<int, ValidateNoWorkerWrite> SearchAltPathForScope;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> SecurityCookie;
extern AccessControlled<int, ValidateNoWorkerWrite> Self_build;
extern AccessControlled<int, ValidateNoWorkerWrite> Synchronous_EH;
extern AccessControlled<int, ValidateNoWorkerWrite> TargetWinRT;
struct tagSYMLIST;
extern AccessControlled<tagSYMLIST *, ValidateNoWorkerWrite> ToBeAllocatedSegs;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> TypeOptCfgFileName;
extern AccessControlled<int, ValidateNoWorkerWrite> TypedIL;
extern AccessControlled<int, ValidateNoWorkerWrite> UseCands;
extern AccessControlled<int, ValidateNoWorkerWrite> UseLinScan;
extern AccessControlled<int, ValidateNoWorkerWrite> UseNewColor;
extern AccessControlled<int, ValidateNoWorkerWrite> UseOldHandlers;
extern AccessControlled<int, ValidateNoWorkerWrite> UserProbe_Flag;
extern AccessControlled<int, ValidateNoWorkerWrite> WinMDOnly;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> WorkerThreadCount;
extern AccessControlled<int, ValidateNoWorkerWrite> WpaBUPass;
extern AccessControlled<int, ValidateNoWorkerWrite> WpaTDPass;
extern AccessControlled<int, ValidateNoWorkerWrite> Wrn4715;
extern AccessControlled<int, ValidateNoWorkerWrite> Wrn4786;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> szPdbMap;

// @ 0x102566c0 exact
void sub_102566c0()
{
    ASynchronous_EH.value = 0;
}

// @ 0x102566d0 exact
void sub_102566d0()
{
    AllModulesSynchronousEH.value = 0;
}

// @ 0x102566e0 exact
void sub_102566e0()
{
    AllocationGranularity.value = 0;
}

// @ 0x102566f0 exact
void sub_102566f0()
{
    AllowCompatibleILVersions.value = 0;
}

// @ 0x10256700 exact
void sub_10256700()
{
    AnsiFlg.value = 0;
}

// @ 0x10256710 exact
void sub_10256710()
{
    Argc.value = 0;
}

// @ 0x10256720 exact
void sub_10256720()
{
    Argv.value = 0;
}

// @ 0x10256730 exact
void sub_10256730()
{
    AssemblyList.value = 0;
}

// @ 0x10256740 exact
void sub_10256740()
{
    BGIChecks.value = 0;
}

// @ 0x10256750 exact
void sub_10256750()
{
    Basename.value = g_100163bc;
}

// @ 0x10256760 exact
void sub_10256760()
{
    CilToObjPass.value = 0;
}

// @ 0x10256770 exact
void sub_10256770()
{
    CluiPath.value = 0;
}

// @ 0x10256780 exact
void sub_10256780()
{
    CodeBasedStrings.value = 0;
}

// @ 0x10256790 exact
void sub_10256790()
{
    CodeInComdat.value = 0;
}

// @ 0x102567a0 exact
void sub_102567a0()
{
    CompFlag.value = 0;
}

// @ 0x102567b0 exact
void sub_102567b0()
{
    Debug_stackfill.value = 0xcccccccc;
}

// @ 0x102567c0 exact
void sub_102567c0()
{
    DiagnosticMutexHandleName.value = 0;
}

// @ 0x102567d0 exact
void sub_102567d0()
{
    DontTrapExceptions.value = 0;
}

// @ 0x102567e0 exact
void sub_102567e0()
{
    ECGGlobalCallSiteCount.value = 0;
}

// @ 0x102567f0 exact
void sub_102567f0()
{
    ECoff.value = 0;
}

// @ 0x10256800 exact
void sub_10256800()
{
    Eentry_list.value = 0;
}

// @ 0x10256810 exact
void sub_10256810()
{
    EmitIDRefProcSym.value = 0;
}

// @ 0x10256820 exact
void sub_10256820()
{
    EntriesHaveBothTIAndID.value = 0;
}

// @ 0x10256830 exact
void sub_10256830()
{
    EpilogUnwind.value = 0;
}

// @ 0x10256840 exact
void sub_10256840()
{
    ErrorReportingNoneFlag.value = 0;
}

// @ 0x10256850 exact
void sub_10256850()
{
    ErrorReportingPromptFlag.value = 0;
}

// @ 0x10256860 exact
void sub_10256860()
{
    ErrorReportingQueueFlag.value = 0;
}

// @ 0x10256870 exact
void sub_10256870()
{
    ErrorReportingSendFlag.value = 0;
}

// @ 0x10256880 exact
void sub_10256880()
{
    ExtNamLen.value = 0x101e;
}

// @ 0x10256890 exact
void sub_10256890()
{
    FAnyGloboptEnabled.value = 0;
}

// @ 0x102568a0 exact
void sub_102568a0()
{
    FDoingCodeGen.value = 0;
}

// @ 0x102568b0 exact
void sub_102568b0()
{
    FHomeParams.value = 0;
}

// @ 0x102568c0 exact
void sub_102568c0()
{
    FPogoAnyVirtualCallees.value = 0;
}

// @ 0x102568d0 exact
void sub_102568d0()
{
    Fcvtcil.value = 0;
}

// @ 0x102568e0 exact
void sub_102568e0()
{
    FcvtcilLoadingPch.value = 0;
}

// @ 0x102568f0 exact
void sub_102568f0()
{
    ForceFuncAlign.value = 0;
}

// @ 0x10256900 exact
void sub_10256900()
{
    ForceVC6Debug.value = 0;
}

// @ 0x10256910 exact
void sub_10256910()
{
    FrameChain.value = 0;
}

// @ 0x10256920 exact
void sub_10256920()
{
    GenApplication.value = 0;
}

// @ 0x10256930 exact
void sub_10256930()
{
    GenDll.value = 0;
}

// @ 0x10256940 exact
void sub_10256940()
{
    GenFiber.value = 0;
}

// @ 0x10256950 exact
void sub_10256950()
{
    GoptLoopOptimizeThreshold.value = 0x64;
}

// @ 0x10256960 exact
void sub_10256960()
{
    HaveOpenMP.value = 0;
}

// @ 0x10256970 exact
void sub_10256970()
{
    ILMapThreshold.value = 0;
}

// @ 0x10256980 exact
void sub_10256980()
{
    InliningVolume.value = 3;
}

// @ 0x10256990 exact
void sub_10256990()
{
    Intsize.value = 4;
}

// @ 0x102569a0 exact
void sub_102569a0()
{
    IsCorModule.value = 0;
}

// @ 0x102569b0 exact
void sub_102569b0()
{
    IsaAvailableSymbol.value = 0;
}

// @ 0x102569c0 exact
void sub_102569c0()
{
    LTCGSpeculativeInliningMaxCalleeInstructions.value = 2;
}

// @ 0x102569d0 exact
void sub_102569d0()
{
    LibD.value = 0;
}

// @ 0x102569e0 exact
void sub_102569e0()
{
    LibDd.value = 0;
}

// @ 0x102569f0 exact
void sub_102569f0()
{
    LibL.value = 0;
}

// @ 0x10256a00 exact
void sub_10256a00()
{
    LibLd.value = 0;
}

// @ 0x10256a10 exact
void sub_10256a10()
{
    LibSrchFlg.value = 1;
}

// @ 0x10256a20 exact
void sub_10256a20()
{
    LibT.value = 0;
}

// @ 0x10256a30 exact
void sub_10256a30()
{
    LibTd.value = 0;
}

// @ 0x10256a40 exact
void sub_10256a40()
{
    Loopopt_flag.value = 0;
}

// @ 0x10256a50 exact
void sub_10256a50()
{
    Ltcg.value = 0;
}

// @ 0x10256a60 exact
void sub_10256a60()
{
    LtcgModule.value = 0;
}

// @ 0x10256a70 exact
void sub_10256a70()
{
    MSILLowered.value = 0;
}

// @ 0x10256a80 exact
void sub_10256a80()
{
    MSILLoweredReader.value = 1;
}

// @ 0x10256a90 exact
void sub_10256a90()
{
    MSILOptSize.value = 0;
}

// @ 0x10256aa0 exact
void sub_10256aa0()
{
    MSILOptSpeed.value = 0;
}

// @ 0x10256ab0 exact
void sub_10256ab0()
{
    MTSchedLimit.value = 0;
}

// @ 0x10256ac0 exact
void __fastcall sub_10256ac0(tagMOD *self)
{
    self->tagMOD::tagMOD();
}

// @ 0x10256ad0 exact
void sub_10256ad0()
{
    MaxInlineeSize.value = 0;
}

// @ 0x10256ae0 exact
void sub_10256ae0()
{
    MnUnmRatioFileName.value = 0;
}

// @ 0x10256af0 exact
void sub_10256af0()
{
    ModListHead.value = 0;
}

// @ 0x10256b00 exact
void sub_10256b00()
{
    Msdos.value = 0;
}

// @ 0x10256b10 exact
void sub_10256b10()
{
    Nerrors.value = 0;
}

// @ 0x10256b20 exact
void sub_10256b20()
{
    NoCodeGenPass.value = 0;
}

// @ 0x10256b30 exact
void sub_10256b30()
{
    NoDataSort.value = 0;
}

// @ 0x10256b40 exact
void sub_10256b40()
{
    NoMTDependencies.value = 0;
}

// @ 0x10256b50 exact
void sub_10256b50()
{
    NoNativeMetadata.value = 0;
}

// @ 0x10256b60 exact
void sub_10256b60()
{
    NoTypeOpt.value = 0;
}

// @ 0x10256b70 exact
void sub_10256b70()
{
    NoWinRTOpts.value = 0;
}

// @ 0x10256b80 exact
void sub_10256b80()
{
    NumberOfSections.value = 0;
}

// @ 0x10256b90 exact
void sub_10256b90()
{
    Obj.value = 0;
}

// @ 0x10256ba0 exact
void sub_10256ba0()
{
    ObjDirty.value = 0;
}

// @ 0x10256bb0 exact
void sub_10256bb0()
{
    Obj_name.value = 0;
}

// @ 0x10256bc0 exact
void sub_10256bc0()
{
    OneModuleTargetsWinRT.value = 0;
}

// @ 0x10256bd0 exact
void sub_10256bd0()
{
    OptCodeDebugOff.value = 0;
}

// @ 0x10256be0 exact
void sub_10256be0()
{
    OptCodeDebugOn.value = 0;
}

// @ 0x10256bf0 exact
void sub_10256bf0()
{
    OptRef.value = 0;
}

// @ 0x10256c00 exact
void sub_10256c00()
{
    P2IsCOM.value = 0;
}

// @ 0x10256c10 exact
void sub_10256c10()
{
    P2_Start_Key.value = 0;
}

// @ 0x10256c20 exact
void sub_10256c20()
{
    PDBName.value = 0;
}

// @ 0x10256c30 exact
void sub_10256c30()
{
    RTC_GZFlag.value = 0;
}

// @ 0x10256c50 exact
void sub_10256c50()
{
    ScheduleData.value = 0;
}

// @ 0x10256c60 exact
void sub_10256c60()
{
    SearchAltPathForScope.value = 0;
}

// @ 0x10256c70 exact
void sub_10256c70()
{
    SecurityCookie.value = 0;
}

// @ 0x10256c80 exact
void sub_10256c80()
{
    Self_build.value = 0;
}

// @ 0x10256c90 exact
void sub_10256c90()
{
    Synchronous_EH.value = 0;
}

// @ 0x10256ca0 exact
void sub_10256ca0()
{
    TargetWinRT.value = 0;
}

// @ 0x10256cb0 exact
void sub_10256cb0()
{
    ToBeAllocatedSegs.value = 0;
}

// @ 0x10256cc0 exact
void sub_10256cc0()
{
    TypeOptCfgFileName.value = 0;
}

// @ 0x10256cd0 exact
void sub_10256cd0()
{
    TypedIL.value = 0;
}

// @ 0x10256ce0 exact
void sub_10256ce0()
{
    UseCands.value = 0;
}

// @ 0x10256cf0 exact
void sub_10256cf0()
{
    UseLinScan.value = 1;
}

// @ 0x10256d00 exact
void sub_10256d00()
{
    UseNewColor.value = 1;
}

// @ 0x10256d10 exact
void sub_10256d10()
{
    UseOldHandlers.value = 0;
}

// @ 0x10256d20 exact
void sub_10256d20()
{
    UserProbe_Flag.value = 0;
}

// @ 0x10256d30 exact
void sub_10256d30()
{
    WinMDOnly.value = 0;
}

// @ 0x10256d40 exact
void sub_10256d40()
{
    WorkerThreadCount.value = 4;
}

// @ 0x10256d50 exact
void sub_10256d50()
{
    WpaBUPass.value = 0;
}

// @ 0x10256d60 exact
void sub_10256d60()
{
    WpaTDPass.value = 0;
}

// @ 0x10256d70 exact
void sub_10256d70()
{
    Wrn4715.value = 1;
}

// @ 0x10256d80 exact
void sub_10256d80()
{
    Wrn4786.value = 1;
}

// @ 0x10256d90 exact
void sub_10256d90()
{
    szPdbMap.value = g_100163bc;
}
