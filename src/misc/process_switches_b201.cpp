// build: ltcg /GS /Oi /Zc:wchar_t-
// The compiler's own command line: sets every switch to its default, reads the words, and turns what they said into the
// options of the module (MainMod).
#include <stdlib.h>
#include <string.h>

template <class T, class Validate> class AccessControlled {
public:
    T value;
    operator T() const { return value; }
    T operator->() const { return value; }
    AccessControlled &operator=(T newValue) { value = newValue; return *this; }
};
class ValidateNoWorkerWrite;
typedef AccessControlled<int, ValidateNoWorkerWrite> Switch;
typedef AccessControlled<unsigned, ValidateNoWorkerWrite> NumberSwitch;
typedef AccessControlled<unsigned short *, ValidateNoWorkerWrite> NameSwitch;

enum tagCPUIDENUM {};
class ArchExtensionSupport {
public:
    unsigned char field_0;
    int field_4;
    int field_8;
    void SetArchSupport(tagCPUIDENUM, unsigned);
};

struct tagMOD {
    int field_0;
    unsigned short *sourceName;                     // 4
    unsigned short *objectName;                     // 8
    char field_c[0x2d4 - 0xc];
    unsigned short *listingName;                    // 0x2d4
    char field_2d8[0x330 - 0x2d8];
    int field_330;
    int field_334;
    int field_338;
    char field_33c[0x34c - 0x33c];
    int field_34c;
    int field_350;
    int field_354;
    int field_358;
    unsigned short field_35c;
    ArchExtensionSupport arch;                      // 0x360
    char field_36c[0x388 - 0x36c];
    unsigned field_388_0 : 3;
    unsigned field_388_3 : 1;
    unsigned externalNameLength;                    // 0x38c
    int field_390;
    unsigned flag394_0 : 1;                         // 0x394
    unsigned listing : 1;
    unsigned listCode : 1;                          // the letters c, b, s and u of the listing switch
    unsigned listB : 1;
    unsigned listSource : 1;
    unsigned flag394_5 : 1;
    unsigned listU : 1;
    unsigned flag394_7 : 3;
    unsigned flag394_10 : 1;
    unsigned flag394_11 : 1;
    unsigned flag394_12 : 1;
    unsigned onlySynchronousEh : 1;
    unsigned asynchronousEh : 1;
    unsigned codeInComdat : 1;
    unsigned flag394_16 : 1;
    unsigned flag394_17 : 1;
    unsigned librarySearch : 1;
    unsigned probes : 3;
    unsigned codeBasedStrings : 1;
    unsigned newDebugInfo : 1;
    unsigned flag394_24 : 1;
    unsigned flag394_25 : 1;
    unsigned flag394_26 : 1;
    unsigned homeParams : 1;
    unsigned flag394_28 : 1;
    unsigned epilogUnwind : 1;
    unsigned flag394_30 : 1;
    unsigned flag394_31 : 1;
    unsigned flag398_0 : 1;                         // 0x398
    unsigned flag398_1 : 1;
    unsigned flag398_2 : 1;
    unsigned targetWinRt : 1;
    unsigned flag398_4 : 1;
    unsigned flag398_5 : 1;
    unsigned flag398_6 : 1;
    unsigned flag398_7 : 1;
    unsigned flag398_8 : 1;
    unsigned flag398_9 : 1;
    unsigned flag398_10 : 1;
    unsigned flag398_11 : 1;
    unsigned flag398_12 : 1;
    unsigned flag398_13 : 1;
    unsigned flag398_14 : 1;
    unsigned flag398_15 : 1;
    unsigned flag398_16 : 4;
    unsigned flag398_20 : 1;
    unsigned flag398_21 : 1;
    unsigned flag398_22 : 1;
    unsigned flag398_23 : 4;
    unsigned bgiChecks : 4;
    unsigned noNativeMetadata : 1;
    char field_39c[0x3b0 - 0x39c];
};
tagMOD MainMod;                                     // defined here, so that the link gives it its full size
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> LtcgModule;

extern Switch Synchronous_EH, ASynchronous_EH, CodeInComdat, BGIChecks, LibSrchFlg, CodeBasedStrings,
    ForceVC6Debug, EpilogUnwind, TypedIL, LibLd, LibL, LibTd, LibT, LibDd, LibD, TargetWinRT, NoNativeMetadata,
    FPogoKmode, PogoNoMDSThunks, PogoDisableCompletely, HaveOpenMP, PogoMasterFlag, PogoIncrementalAllowed,
    FPogoOverride, BGIEnabled, FHomeParams, Ltcg, UserProbe_Flag, FWvmSafe;
extern NumberSwitch ExtNamLen;
extern NameSwitch MnUnmRatioFileName, CluiPath, Basename, Obj_name, PDBName, PogoFilename, DiagnosticMutexHandleName;
// Switches without a public name.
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
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80fc;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80f8;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80e8;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80e4;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80e0;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80dc;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80d8;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80d4;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80d0;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80c8;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80c4;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80c0;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80bc;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e80b8;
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
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e8034;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e8030;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e801c;      // a precompiled header, program database or winmd map is given
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e80f4;                  // the listing file, and the letters that say what goes into it
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e80f0;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e80ec;                  // the source file
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e8044;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e8040;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e803c;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e8038;   // the profile, one name for each use of it
struct LIST { void *head; };
extern LIST CIl_List;

struct cmdtab;
extern cmdtab g_102f9928[188];
unsigned short *__cdecl nextword();
void MscProcessPchMap();
void MscProcessPdbMap();
void MscProcessWinmdMap();
char *getmem(unsigned pool, unsigned size);
__declspec(noreturn) void __cdecl fatal(int, ...);
// Stand-ins for callees that live elsewhere: the link sees which of their arguments nobody reads, and passes the first
// ones in registers.
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103f9894;
__declspec(noinline) int crack_cmd(const cmdtab *, unsigned short *word, unsigned short *(__cdecl *)(), int)
{
    g_103f9894.value = word;
    return word != 0;
}
extern unsigned short *g_102fa364;
// @ 0x101d5300 exact
template <>
__declspec(noinline) errno_t __cdecl wcsncpy_s<0x400>(unsigned short (&to)[0x400], const unsigned short *, size_t)
{
    return wcsncpy_s(to, 0x400, g_102fa364, (size_t)-1);
}
__declspec(noinline) void check_filename(unsigned short *name, unsigned)
{
    if (wcspbrk(name, 0))
        fatal(0x51, name, 0x104);
}
__declspec(noinline) void ArchExtensionSupport::SetArchSupport(tagCPUIDENUM cpu, unsigned)
{
    field_4 = cpu;
}
extern AccessControlled<void *, ValidateNoWorkerWrite> g_103f9890;
__declspec(noinline) void __cdecl SetDiagnosticMutex(unsigned short *name)
{
    (int &)g_103f9890.value = name != 0;
}

// @ 0x100f8ea0 forced 0,1,2,4,6,8,9,10,12,14,15,16,17,19,21,23,25,26,29,31,32,33,34,35,36,38,40,41,43,45,46,57,59,62,72,74,79,80,82,84,85,47,49,51,53,55,56,60,5,7,37,42,44,48,50,52,54,73/3,11,13,18,20,22,24,27,28,30,39,61,63,64,65,66,67,68,69,70,71,75,76,77,78,58,81,83; frame align pad+callee; swap 277; reg t1183 ecx; reg ?MainMod@@3UtagMOD@@A$14 edx; reg t1184 ecx; reg t1185 ecx; order 0 21 < 22 < 23 < 24 < 25 < 26 < 19; order 21 18 < 12
void MscProcessSwitches()
{
    // The text of an unknown switch. As an array of int its first element is cleared with the shared zero, as in the
    // original; as an array of unsigned short it takes a zero of its own.
    unsigned unknownWords[0x200] = { 0 };
    unsigned short (&unknown)[0x400] = (unsigned short (&)[0x400])unknownWords;
    memset(&MainMod, 0, sizeof MainMod);
    // Placing g_103e80e8.value = 1 before g_103e80bc.value = -1 lets the constant-1 setup (xor/inc edi) precede add esp, 0xc and
    // or [g_103e80bc.value], -1; order 0 in docs/forced/100f8ea0.txt restores the store after g_103e80e4.value = 0.
    g_103e80e8.value = 1;
    g_103e80bc.value = -1;
    g_103e80fc.value = 0;
    g_103e80f8.value = 0;
    g_103e80f0.value = 0;
    g_103e80f4.value = 0;
    g_103e80e0.value = 0;
    g_103e80e4.value = 0;
    g_103e814c.value = 0;
    g_103e80c8.value = 0;
    Synchronous_EH = 0;
    ASynchronous_EH = 0;
    CodeInComdat = 0;
    g_103e8150.value = 3;
    g_103e80d0.value = 0;
    g_103e80d4.value = 0;
    BGIChecks = 0;
    g_103e8070.value = 0;
    g_103e8074.value = 0;
    g_103e8078.value = 0;
    g_103e8154.value = 0;
    g_103e807c.value = 0;
    g_103e8080.value = 0;
    g_103e8084.value = 0;
    LibSrchFlg = 1;
    g_103e80dc.value = 0;
    g_103e80d8.value = 0;
    CodeBasedStrings = 0;
    ExtNamLen = 0x101e;
    ForceVC6Debug = 0;
    g_103e80b0.value = 6;
    EpilogUnwind = 0;
    g_103e8088.value = 0;
    g_103e808c.value = 0;
    g_103e8090.value = 0;
    g_103e8094.value = 0;
    g_103e8098.value = 0;
    g_103e809c.value = 0;
    g_103e80a0.value = 0;
    g_103e80a4.value = 1;
    g_103e80b8.value = 1;
    MnUnmRatioFileName = 0;
    CluiPath = 0;
    g_103e8120.value = 0;
    g_103e8124.value = 0;
    g_103e8128.value = 0;
    g_103e812c.value = 0;
    g_103e80a8.value = 1;
    g_103e8130.value = 0;
    g_103e8134.value = 0;
    TypedIL = 0;
    g_103e8148.value = 0;
    LibLd = 0;
    LibL = 0;
    LibTd = 0;
    LibT = 0;
    LibDd = 0;
    LibD = 0;
    TargetWinRT = 0;
    NoNativeMetadata = 0;

    int result;
    do {
        result = crack_cmd(g_102f9928, nextword(), nextword, 0);
        if (!result)
            break;
        if (result == 6)
            wcsncpy_s(unknown, g_102fa364, (size_t)-1);
        if (g_103e801c.value)
            MscProcessPchMap();
        if (g_103e8030.value)
            MscProcessPdbMap();
        if (g_103e8034.value)
            MscProcessWinmdMap();
    } while (result);
    if (unknown[0])
        fatal(7, unknown, L"p2");
    if (ExtNamLen > 0x101e)
        ExtNamLen = 0x101e;

    check_filename(Basename, 0x104);
    check_filename(Obj_name, 0x104);
    check_filename(g_103e80f4.value, 0x104);
    if (g_103e80ec.value) {
        unsigned short *name = g_103e80ec.value;
        g_103e80ec.value = (unsigned short *)getmem(5, 0x208);
        _wfullpath(g_103e80ec.value, name, 0x104);
    }
    check_filename(g_103e80ec.value, 0x104);
    check_filename(PDBName, 0x104);

    if (g_103e8134.value)
        g_103e8130.value = 0;
    PogoNoMDSThunks = PogoNoMDSThunks | FPogoKmode;
    if (!PogoDisableCompletely) {
        if (g_103e803c.value) {
            PogoFilename = g_103e803c.value;
            PogoMasterFlag = 2;
        } else if (g_103e8044.value) {
            PogoFilename = g_103e8044.value;
            PogoMasterFlag = 2;
            PogoIncrementalAllowed = 1;
        } else if (g_103e8040.value) {
            PogoFilename = g_103e8040.value;
            FPogoOverride = 1;
        } else if (g_103e8038.value) {
            PogoFilename = g_103e8038.value;
            PogoMasterFlag = 1;
        }
        check_filename(PogoFilename, 0x104);
        if (HaveOpenMP && PogoMasterFlag)
            fatal(0x136);
    }
    if (CIl_List.head)
        Ltcg = 1;

    MainMod.listing = g_103e80f8.value;
    MainMod.listingName = g_103e80f4.value;
    MainMod.flag394_5 = g_103e80fc.value;
    MainMod.flag394_7 = g_103e80e8.value;
    MainMod.flag394_10 = g_103e80e4.value;
    MainMod.flag398_6 = g_103e814c.value;
    MainMod.flag394_11 = g_103e80e0.value;
    MainMod.flag394_12 = g_103e80c8.value;
    MainMod.onlySynchronousEh = Synchronous_EH && !ASynchronous_EH;
    MainMod.asynchronousEh = ASynchronous_EH;
    MainMod.codeInComdat = CodeInComdat;
    MainMod.flag394_16 = g_103e80d0.value;
    MainMod.flag394_17 = g_103e80d4.value;
    MainMod.bgiChecks = BGIChecks;
    BGIEnabled = BGIEnabled || BGIChecks;
    MainMod.librarySearch = LibSrchFlg;
    MainMod.objectName = Obj_name;
    MainMod.sourceName = g_103e80ec.value;
    MainMod.codeBasedStrings = CodeBasedStrings;
    MainMod.externalNameLength = ExtNamLen;
    MainMod.newDebugInfo = !ForceVC6Debug;
    if (PogoMasterFlag)
        g_103e80bc.value = 2;
    MainMod.field_34c = g_103e80bc.value;
    MainMod.field_350 = g_103e80c0.value;
    MainMod.field_354 = TypedIL;
    if (g_103e80b0.value == 7)
        MainMod.arch.SetArchSupport((tagCPUIDENUM)7, 0);
    else if (g_103e80b0.value == 5)
        MainMod.arch.SetArchSupport((tagCPUIDENUM)5, 0);
    else
        MainMod.arch.SetArchSupport((tagCPUIDENUM)4, 0);

    MainMod.flag394_30 = g_103e8088.value;
    int flag398_15 = !g_103e808c.value;
    __assume(flag398_15 <= 1);
    MainMod.flag398_16 = g_103e8090.value;
    MainMod.flag398_20 = g_103e8094.value;
    MainMod.flag398_21 = g_103e8098.value;
    MainMod.flag398_22 = g_103e809c.value;
    MainMod.flag398_23 = g_103e80a0.value;
    MainMod.flag398_15 = flag398_15;
    if (LtcgModule) {
        if (!LtcgModule->flag398_15)
            MainMod.flag398_15 = 0;
        if (LtcgModule->flag398_20)
            MainMod.flag398_20 = 1;
        if (LtcgModule->flag398_21)
            MainMod.flag398_21 = 1;
        if (LtcgModule->flag398_16 > 0)
            MainMod.flag398_16 = LtcgModule->flag398_16;
        if (LtcgModule->flag398_23 > 0)
            MainMod.flag398_23 = LtcgModule->flag398_23;
    }
    MainMod.flag398_7 = g_103e8070.value;
    MainMod.flag398_8 = g_103e8074.value;
    MainMod.flag398_9 = g_103e8078.value;
    MainMod.flag398_10 = g_103e807c.value;
    MainMod.flag398_11 = g_103e8080.value;
    MainMod.flag398_12 = g_103e8084.value;
    MainMod.flag398_13 = g_103e80a4.value;
    MainMod.flag398_14 = g_103e8154.value;
    MainMod.flag394_25 = g_103e80a8.value;
    MainMod.flag394_26 = g_103e80ac.value;
    MainMod.field_35c = g_103e8150.value;
    MainMod.homeParams = FHomeParams;
    MainMod.flag394_28 = g_103e80b4.value;
    MainMod.epilogUnwind = EpilogUnwind;
    MainMod.flag394_31 = g_103e80b8.value;
    MainMod.targetWinRt = TargetWinRT;
    MainMod.noNativeMetadata = NoNativeMetadata;

    if (g_103e80c4.value) {
        MainMod.listingName = 0;
    } else {
        if (LtcgModule && LtcgModule->listing) {
            MainMod.listing = LtcgModule->listing;
            MainMod.listCode = LtcgModule->listCode;
            MainMod.listSource = LtcgModule->listSource;
            MainMod.listB = LtcgModule->listB;
            MainMod.listU = LtcgModule->listU;
        } else if (g_103e80f0.value) {
            MainMod.listing = 1;
            if (wcspbrk(g_103e80f0.value, L"cC"))
                MainMod.listCode = 1;
            if (wcspbrk(g_103e80f0.value, L"sS"))
                MainMod.listSource = 1;
            if (wcspbrk(g_103e80f0.value, L"bB"))
                MainMod.listB = 1;
            if (wcspbrk(g_103e80f0.value, L"uU"))
                MainMod.listU = 1;
        }
        if (MainMod.listingName) {
            MainMod.listing = 1;
        } else if (MainMod.listing) {
            if (MainMod.sourceName) {
                unsigned short name[0x100];
                unsigned short path[0x104];
                _wsplitpath_s(MainMod.sourceName, 0, 0, 0, 0, name, 0x100, 0, 0);
                wcscpy_s(path, 0x104, name);
                wcscat_s(path, 0x104, MainMod.listCode ? L".cod" : L".asm");
                MainMod.listingName = _wcsdup(path);
            }
        }
        MainMod.flag394_0 = MainMod.listing | MainMod.listCode;
    }

    MainMod.probes = g_103e80d8.value | g_103e80dc.value << 1 | MainMod.flag398_11 << 2;
    if (MainMod.probes)
        UserProbe_Flag = 1;
    MainMod.field_388_3 = !g_103e8128.value;
    if (g_103e8128.value) {
        FWvmSafe = 1;
        g_103e8120.value = 1;
    }
    MainMod.flag398_0 = g_103e8120.value;
    MainMod.flag398_1 = g_103e8124.value;
    MainMod.flag398_2 = g_103e812c.value;
    MainMod.field_330 = 0;
    MainMod.field_334 = 0;
    MainMod.field_338 = 0;
    MainMod.flag398_4 = g_103e8130.value;
    MainMod.flag398_5 = g_103e8148.value;
    SetDiagnosticMutex(Ltcg ? 0 : (unsigned short *)DiagnosticMutexHandleName);
}
