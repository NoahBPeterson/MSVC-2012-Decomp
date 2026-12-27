// One-word global initialisers from globals.obj: each clears the wrapped
// global it names. The functions carry their addresses; the globals have
// public names.
#include "startup.h"

struct tagASSEMBLYLIST;
struct tagSYMBOL;
class ValidateNoWorkerRead {};
struct tagMOD;
extern rwlock *global_symtab_lock;
struct _iobuf;
struct tagSYMLIST;

// @ 0x102566c0 exact
AccessControlled<int, ValidateNoWorkerWrite> ASynchronous_EH;

// @ 0x102566d0 exact
AccessControlled<unsigned char, ValidateNoWorkerWrite> AllModulesSynchronousEH;

// @ 0x102566e0 exact
AccessControlled<unsigned, ValidateNoWorkerWrite> AllocationGranularity;

// @ 0x102566f0 exact
AccessControlled<int, ValidateNoWorkerWrite> AllowCompatibleILVersions;

// @ 0x10256700 exact
AccessControlled<int, ValidateNoWorkerWrite> AnsiFlg;

// @ 0x10256710 exact
AccessControlled<int, ValidateNoWorkerWrite> Argc;

// @ 0x10256720 exact
AccessControlled<unsigned short **, ValidateNoWorkerWrite> Argv;

// @ 0x10256730 exact
AccessControlled<tagASSEMBLYLIST *, NoValidation> AssemblyList;

// @ 0x10256740 exact
AccessControlled<int, ValidateNoWorkerWrite> BGIChecks;

// @ 0x10256750 exact
AccessControlled<unsigned short *, ValidateNoWorkerWrite> Basename((unsigned short *)L"");

// @ 0x10256760 exact
AccessControlled<int, ValidateNoWorkerWrite> CilToObjPass;

// @ 0x10256770 exact
AccessControlled<unsigned short *, ValidateNoWorkerWrite> CluiPath;

// @ 0x10256780 exact
AccessControlled<int, ValidateNoWorkerWrite> CodeBasedStrings;

// @ 0x10256790 exact
AccessControlled<int, ValidateNoWorkerWrite> CodeInComdat;

// @ 0x102567a0 exact
AccessControlled<int, ValidateNoWorkerWrite> CompFlag;

// @ 0x102567b0 exact
AccessControlled<unsigned, ValidateNoWorkerWrite> Debug_stackfill(0xcccccccc);

// @ 0x102567c0 exact
AccessControlled<unsigned short *, ValidateNoWorkerWrite> DiagnosticMutexHandleName;

// @ 0x102567d0 exact
AccessControlled<int, ValidateNoWorkerWrite> DontTrapExceptions;

// @ 0x102567e0 exact
InterlockedCounter<long> ECGGlobalCallSiteCount;

// @ 0x102567f0 exact
AccessControlled<int, ValidateNoWorkerWrite> ECoff;

// @ 0x10256800 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;

// @ 0x10256810 exact
AccessControlled<int, ValidateNoWorkerWrite> EmitIDRefProcSym;

// @ 0x10256820 exact
AccessControlled<int, ValidateNoWorkerWrite> EntriesHaveBothTIAndID;

// @ 0x10256830 exact
AccessControlled<int, ValidateNoWorkerWrite> EpilogUnwind;

// @ 0x10256840 exact
AccessControlled<int, ValidateNoWorkerWrite> ErrorReportingNoneFlag;

// @ 0x10256850 exact
AccessControlled<int, ValidateNoWorkerWrite> ErrorReportingPromptFlag;

// @ 0x10256860 exact
AccessControlled<int, ValidateNoWorkerWrite> ErrorReportingQueueFlag;

// @ 0x10256870 exact
AccessControlled<int, ValidateNoWorkerWrite> ErrorReportingSendFlag;

// @ 0x10256880 exact
AccessControlled<unsigned, ValidateNoWorkerWrite> ExtNamLen(0x101e);

// @ 0x10256890 exact
RaceToWrite<int, ValidateNoWorkerRead> FAnyGloboptEnabled;

// @ 0x102568a0 exact
AccessControlled<int, ValidateNoWorkerWrite> FDoingCodeGen;

// @ 0x102568b0 exact
AccessControlled<int, ValidateNoWorkerWrite> FHomeParams;

// @ 0x102568c0 exact
AccessControlled<int, ValidateNoWorkerWrite> FPogoAnyVirtualCallees;

// @ 0x102568d0 exact
AccessControlled<int, ValidateNoWorkerWrite> Fcvtcil;

// @ 0x102568e0 exact
AccessControlled<int, ValidateNoWorkerWrite> FcvtcilLoadingPch;

// @ 0x102568f0 exact
AccessControlled<int, ValidateNoWorkerWrite> ForceFuncAlign;

// @ 0x10256900 exact
AccessControlled<int, ValidateNoWorkerWrite> ForceVC6Debug;

// @ 0x10256910 exact
AccessControlled<int, ValidateNoWorkerWrite> FrameChain;

// @ 0x10256920 exact
AccessControlled<int, ValidateNoWorkerWrite> GenApplication;

// @ 0x10256930 exact
AccessControlled<int, ValidateNoWorkerWrite> GenDll;

// @ 0x10256940 exact
AccessControlled<int, ValidateNoWorkerWrite> GenFiber;

// @ 0x10256950 exact
AccessControlled<int, ValidateNoWorkerWrite> GoptLoopOptimizeThreshold(0x64);

// @ 0x10256960 exact
AccessControlled<int, ValidateNoWorkerWrite> HaveOpenMP;

// @ 0x10256970 exact
AccessControlled<unsigned, ValidateNoWorkerWrite> ILMapThreshold;

// @ 0x10256980 exact
AccessControlled<int, ValidateNoWorkerWrite> InliningVolume(3);

// @ 0x10256990 exact
AccessControlled<int, ValidateNoWorkerWrite> Intsize(4);

// @ 0x102569a0 exact
AccessControlled<int, NoValidation> IsCorModule;

// @ 0x102569b0 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> IsaAvailableSymbol;

// @ 0x102569c0 exact
AccessControlled<unsigned, ValidateNoWorkerWrite> LTCGSpeculativeInliningMaxCalleeInstructions(2);

// @ 0x102569d0 exact
AccessControlled<int, ValidateNoWorkerWrite> LibD;

// @ 0x102569e0 exact
AccessControlled<int, ValidateNoWorkerWrite> LibDd;

// @ 0x102569f0 exact
AccessControlled<int, ValidateNoWorkerWrite> LibL;

// @ 0x10256a00 exact
AccessControlled<int, ValidateNoWorkerWrite> LibLd;

// @ 0x10256a10 exact
AccessControlled<int, ValidateNoWorkerWrite> LibSrchFlg(1);

// @ 0x10256a20 exact
AccessControlled<int, ValidateNoWorkerWrite> LibT;

// @ 0x10256a30 exact
AccessControlled<int, ValidateNoWorkerWrite> LibTd;

// @ 0x10256a40 exact
AccessControlled<int, ValidateNoWorkerWrite> Loopopt_flag;

// @ 0x10256a50 exact
AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

// @ 0x10256a60 exact
AccessControlled<tagMOD *, ValidateNoWorkerWrite> LtcgModule;

// @ 0x10256a70 exact
AccessControlled<int, ValidateNoWorkerWrite> MSILLowered;

// @ 0x10256a80 exact
AccessControlled<int, ValidateNoWorkerWrite> MSILLoweredReader(1);

// @ 0x10256a90 exact
AccessControlled<int, ValidateNoWorkerWrite> MSILOptSize;

// @ 0x10256aa0 exact
AccessControlled<int, ValidateNoWorkerWrite> MSILOptSpeed;

// @ 0x10256ab0 exact
AccessControlled<unsigned, ValidateNoWorkerWrite> MTSchedLimit;

// @ 0x10256ad0 exact
AccessControlled<int, ValidateNoWorkerWrite> MaxInlineeSize;

// @ 0x10256ae0 exact
AccessControlled<unsigned short *, ValidateNoWorkerWrite> MnUnmRatioFileName;

// @ 0x10256af0 exact
AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;

// @ 0x10256b00 exact
AccessControlled<int, ValidateNoWorkerWrite> Msdos;

// @ 0x10256b10 exact
InterlockedCounter<long> Nerrors;

// @ 0x10256b20 exact
AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

// @ 0x10256b30 exact
AccessControlled<int, ValidateNoWorkerWrite> NoDataSort;

// @ 0x10256b40 exact
AccessControlled<int, ValidateNoWorkerWrite> NoMTDependencies;

// @ 0x10256b50 exact
AccessControlled<int, ValidateNoWorkerWrite> NoNativeMetadata;

// @ 0x10256b60 exact
AccessControlled<int, ValidateNoWorkerWrite> NoTypeOpt;

// @ 0x10256b70 exact
AccessControlled<int, ValidateNoWorkerWrite> NoWinRTOpts;

// @ 0x10256b80 exact
LockedAccess<int, global_symtab_lock> NumberOfSections;

// @ 0x10256b90 exact
AccessControlled<_iobuf *, ValidateNoWorkerWrite> Obj;

// @ 0x10256ba0 exact
AccessControlled<int, ValidateNoWorkerWrite> ObjDirty;

// @ 0x10256bb0 exact
AccessControlled<unsigned short *, ValidateNoWorkerWrite> Obj_name;

// @ 0x10256bc0 exact
AccessControlled<unsigned char, ValidateNoWorkerWrite> OneModuleTargetsWinRT;

// @ 0x10256bd0 exact
AccessControlled<int, ValidateNoWorkerWrite> OptCodeDebugOff;

// @ 0x10256be0 exact
AccessControlled<int, ValidateNoWorkerWrite> OptCodeDebugOn;

// @ 0x10256bf0 exact
AccessControlled<int, ValidateNoWorkerWrite> OptRef;

// @ 0x10256c00 exact
AccessControlled<int, ValidateNoWorkerWrite> P2IsCOM;

// @ 0x10256c10 exact
AccessControlled<unsigned long, ValidateNoWorkerWrite> P2_Start_Key;

// @ 0x10256c20 exact
AccessControlled<unsigned short *, ValidateNoWorkerWrite> PDBName;

// @ 0x10256c30 exact
AccessControlled<int, ValidateNoWorkerWrite> RTC_GZFlag;

// @ 0x10256c50 exact
AccessControlled<int, ValidateNoWorkerWrite> ScheduleData;

// @ 0x10256c60 exact
AccessControlled<int, ValidateNoWorkerWrite> SearchAltPathForScope;

// @ 0x10256c70 exact
AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> SecurityCookie;

// @ 0x10256c80 exact
AccessControlled<int, ValidateNoWorkerWrite> Self_build;

// @ 0x10256c90 exact
AccessControlled<int, ValidateNoWorkerWrite> Synchronous_EH;

// @ 0x10256ca0 exact
AccessControlled<int, ValidateNoWorkerWrite> TargetWinRT;

// @ 0x10256cb0 exact
AccessControlled<tagSYMLIST *, ValidateNoWorkerWrite> ToBeAllocatedSegs;

// @ 0x10256cc0 exact
AccessControlled<unsigned short *, ValidateNoWorkerWrite> TypeOptCfgFileName;

// @ 0x10256cd0 exact
AccessControlled<int, ValidateNoWorkerWrite> TypedIL;

// @ 0x10256ce0 exact
AccessControlled<int, ValidateNoWorkerWrite> UseCands;

// @ 0x10256cf0 exact
AccessControlled<int, ValidateNoWorkerWrite> UseLinScan(1);

// @ 0x10256d00 exact
AccessControlled<int, ValidateNoWorkerWrite> UseNewColor(1);

// @ 0x10256d10 exact
AccessControlled<int, ValidateNoWorkerWrite> UseOldHandlers;

// @ 0x10256d20 exact
AccessControlled<int, ValidateNoWorkerWrite> UserProbe_Flag;

// @ 0x10256d30 exact
AccessControlled<int, ValidateNoWorkerWrite> WinMDOnly;

// @ 0x10256d40 exact
AccessControlled<unsigned long, ValidateNoWorkerWrite> WorkerThreadCount(4);

// @ 0x10256d50 exact
AccessControlled<int, ValidateNoWorkerWrite> WpaBUPass;

// @ 0x10256d60 exact
AccessControlled<int, ValidateNoWorkerWrite> WpaTDPass;

// @ 0x10256d70 exact
AccessControlled<int, ValidateNoWorkerWrite> Wrn4715(1);

// @ 0x10256d80 exact
AccessControlled<int, ValidateNoWorkerWrite> Wrn4786(1);

// @ 0x10256d90 exact
AccessControlled<unsigned short *, ValidateNoWorkerWrite> szPdbMap((unsigned short *)L"");
