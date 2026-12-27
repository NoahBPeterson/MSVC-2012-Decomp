// Types and globals of the profile-guided code-ordering pass (pogocg.obj).
// Offsets are read off the code of 17.00.61030.
#pragma once

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];                       // 0x00
    void *field_8;                         // 0x08
    char field_c[0xc];                     // 0x0c
    tagSYMBOL *field_18;                   // 0x18
    int field_20;                          // 0x1c
    char field_24[0x14];                   // 0x20
    unsigned char field_34;                // 0x34
    char pad_35[6];                        // 0x35
    unsigned field_3b;                     // 0x3b
    char pad_3f[0x19];                     // 0x3f
    unsigned field_58;                     // 0x58
    char pad[0x24];                        // 0x5c
    tagSYMBOL *field_80;                   // 0x80
    tagSYMBOL **field_84;                  // 0x84
    unsigned field_88;                     // 0x88
    char pad2[0x1a];                       // 0x8c
    unsigned field_a6;                     // 0xa6
    tagSYMBOL *field_aa;                   // 0xaa
    unsigned flags_ae;                     // 0xae
    char pad5[0x11];                       // 0xb2
    unsigned char field_c3;                // 0xc3
    char pad6[3];                          // 0xc4
    unsigned field_c7;                     // 0xc7
    unsigned field_cb;                     // 0xcb
    char pad8[4];                          // 0xcf
    unsigned field_d3;                     // 0xd3
    unsigned field_d7;                     // 0xd7
    char pad10[0x21];                      // 0xdb
    unsigned field_fc;                     // 0xfc
};
#pragma pack(pop)

struct tagCALLGRAPHCALLSITE;
struct tagCALLGRAPHEDGEINFO { char pad[4]; tagSYMBOL *sym; };

struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;             // 0x0
    char pad0[8];
    union {
        unsigned field_c;               // 0xc
        tagCALLGRAPHEDGEINFO *info;
    };
    tagCALLGRAPHCALLSITE *callees;       // 0x10
};

struct tagCALLGRAPHNODE;

struct tagCALLGRAPHCALLSITE {
    tagCALLGRAPHCALLSITE *next;          // 0
    char pad0[4];
    int field_8;                        // 8
    unsigned short field_c;             // 0xc
    char pad2[2];
};

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;             // 0
    tagSYMBOL *sym;                     // 4
    char pad0[4];
    tagCALLGRAPHEDGE *callees;          // 0xc
    char pad1[0x34];
    tagCALLGRAPHEDGE *field_44;         // 0x44
    char pad2[0x77];                    // 0x48
    unsigned field_bf;                  // 0xbf
    unsigned field_c3;                  // 0xc3
    unsigned field_c7;                  // 0xc7
    unsigned field_cb;                  // 0xcb
    char pad2a[0xc];                    // 0xcf
    unsigned field_db;                  // 0xdb
    unsigned char field_df;             // 0xdf
    char pad2b[7];                      // 0xe0
    unsigned short field_e7;            // 0xe7
    char pad3[0x13];                    // 0xe9
    unsigned flags_fc;                  // 0xfc
};
#pragma pack(pop)

class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };

extern unsigned *g_103fa204;
extern unsigned g_103fa208;
extern unsigned g_103fa20c;
extern unsigned g_103fa210;
extern unsigned g_103fa214;
extern tagSYMBOL *g_103fa218;
extern unsigned *g_103fa21c;
extern void *g_103fa244;
extern tagCALLGRAPHNODE *g_103fa200;

extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern int Ltcg;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> EntryOrderList;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;
extern int OptRef;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoStaInstLiveCount;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoNoMDSThunks;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoAnyVirtualCallees;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoPagePacker;
extern int FPogoSkipPGOPT;
extern int FWvmSafe;
extern int NoCodeGenPass;
extern int PogoIncrementalAllowed;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
struct _iobuf;
extern AccessControlled<_iobuf *, ValidateNoWorkerWrite> PogoLogFile;
extern int PogoPGDName;
extern void *ModListHead;
extern int PogoNoCodeGenPass;

extern const char *const PogoProbeFlavorNames[];
extern char g_1003c550[];
extern char g_1003c580[];
extern char g_1003c5a0[];
extern char g_1003c5d8[];
extern char g_1003c5f4[];
extern void *g_103e5f4c;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> Seg_align;

extern __declspec(thread) tagSYMBOL *tls_dd24;
extern __declspec(thread) void *tls_850;
extern __declspec(thread) void *tls_854;

// Imported / public functions
extern "C" __declspec(dllimport) unsigned __stdcall PogoDbGetSymbolHashPrime();
int __fastcall LayoutThreadLayoutNodes(tagCALLGRAPHNODE **list);
void __fastcall PogoCgInitOrderList();
void __fastcall PogoCgEstimateRunTimeConstraints();
void __fastcall PogoCgTrackImportEntry(tagSYMBOL *);
void __fastcall PogoCgDontProbe(tagSYMBOL *);
tagCALLGRAPHCALLSITE *__fastcall PogoCgFindCallGraphCallSite(tagCALLGRAPHEDGE *, unsigned);
tagCALLGRAPHEDGE *__fastcall PogoCgFindCallGraphCallee(tagCALLGRAPHNODE *, tagSYMBOL *);
void __fastcall PogoCgMarkRecursiveCallee(tagCALLGRAPHEDGE *);
void __fastcall CgBottomUpVirtualCall(tagCALLGRAPHNODE *);
void __fastcall CgIdentifyRecursion();
void __fastcall CgBottomUpOrder(int);
unsigned __fastcall PogoCgGenerateLTCGOrderList();
void __fastcall PogoCgAddImportEntries();
void __fastcall PogoCgInitCallGraphPaths();
void __fastcall PogoCgPrePass(int);
tagSYMBOL *__fastcall PogoCgDuplicateInternalSymbol(tagSYMBOL *);
void __fastcall PogoCgPrePassNoLTCG(tagSYMBOL *);
void __fastcall PogoCgEstimateRunTimeConstraints2();
void __fastcall PogoCgDetermineAttributes();
unsigned long __fastcall PogoCgBuildPogoSymIdToSsrMap();
void __fastcall PogoCgInitOrderList2();
void __fastcall PogoCgCreateThunk(tagSYMBOL *);
void __fastcall PogoCgInlBenefit(void *);
void __fastcall PogoCgReadPGDCallgraphInfo();
void __fastcall PogoCgInitCallGraph();
void __fastcall PogoCgWriteCallGraph();
void __fastcall PogoCgExamineFunc(void *, tagCALLGRAPHNODE *);
void __fastcall PogoSetPogoInstMemoryReservationMode(int);

void __fastcall startproc(tagSYMBOL *);
void __fastcall endproc();
void __fastcall PogoFunctionInit(tagSYMBOL *);
struct tagFUNC;
tagFUNC *__fastcall dop2_GetInitialTuples();
extern "C" __declspec(dllimport) void __stdcall PogoDbCloseFunction();
extern "C" __declspec(dllimport) void *__stdcall PogoDbGetSymtabRecord(int);
void __fastcall CgRemoveCallees(void *);
void __fastcall PogoCgExamineFunc2(void *, tagCALLGRAPHNODE *);
unsigned __fastcall PogoFgComputeChecksum();
unsigned __stdcall PogoDbReadFunctionChecksum(void *);
char *__fastcall und_name_aux(tagSYMBOL *, int, int);
int __cdecl PogoPrint(int, const char *, ...);
void __fastcall MscCheckAsm();
int __fastcall PogoAlwaysInline(tagSYMBOL *);
void __fastcall CgAllocNode();
void __fastcall CgAllocCallee();
void __fastcall MarkForInstantiation(tagSYMBOL *);
void __fastcall SSGetBESym();
void __fastcall InlBenefit();
void __fastcall get_ipReturnedParamsBv(void *);
void __fastcall get_ipKillDerefParamsBv(void *);
void __fastcall get_ipRefDerefParamsBv(void *);
void *__fastcall BvAllocPbv(int);
void __fastcall SbvCopy(void *, void *);
void __fastcall SbvAnd(void *, void *);
int __fastcall SbvCount(void *);
void __fastcall SbvTestBit(void *, void *);
void __fastcall FindNext();
void __fastcall SSSetKey(tagSYMBOL *, int);
unsigned long __fastcall newkey();
void __fastcall SsrSegmap(tagSYMBOL *, int);
tagSYMBOL *__fastcall putsym(void *, tagSYMBOL *, int);
void *__fastcall getmem(int, int);
void __fastcall freemem(int, int);
tagSYMBOL *__fastcall dupsym(tagSYMBOL *, int);
void __fastcall PogoCgAddToOrderList(tagSYMBOL *, unsigned);
extern "C" long __cdecl _InterlockedIncrement(volatile long *);
extern "C" long __cdecl _InterlockedExchangeAdd(volatile long *, long);
#pragma intrinsic(_InterlockedIncrement)
#pragma intrinsic(_InterlockedExchangeAdd)
extern int ExtNumber;
extern char Symtab0[];
int __fastcall alldiv(int, int, int, int);
int __fastcall assert(int, int);
void __fastcall fatal(int, int);
void __fastcall PogoModuleInit(void *);
void __fastcall ModFindL2GlobDefSymByName(void *, char *);
void __fastcall new_init();
void __fastcall put_init(void *);
void __fastcall to_be_emitted(tagSYMBOL *);
void __fastcall InitCreateSymbolicSubrec(void *, void *, int, int, int);
void __fastcall PogoCgEnumCallGraphPaths();
tagSYMBOL *__fastcall PogoLocateFunction(tagSYMBOL *, int, char *);
void __fastcall PogoMightInline();
int __fastcall InlCanInlineDllImport();
void __fastcall seginit(void *);
void *__fastcall newseg(void *, void *, int, int, unsigned long);
void __fastcall PogoDbOpenCallGraph(void *);
void __fastcall PogoDbCloseCallGraph();
void __fastcall PogoDbWriteCallGraphStart(int);
void __fastcall PogoDbWriteCallGraphEnd();
void __fastcall PogoDbWriteCallGraphNode(int, int, int, int, int, int, int);
void __fastcall PogoDbWriteCallGraphCallee(int, int, int, int);
void __fastcall PogoDbWriteCallGraphCalleeInlineSavings(int, int);
void __fastcall PogoDbWriteCallGraphCalleeFoldedCmp(int, int);
void __fastcall PogoDbWriteExtraInlSavingsStart(int);
void __fastcall PogoDbWriteExtraInlSavings(int, int, int, int, int, int);
void __fastcall PogoDbWriteExtraInlSavingsEnd();
void __fastcall PogoDbWriteVCallTarget(int);
void __fastcall PogoDbLookupFunctionRef(int, int, int);
void __fastcall PogoDbWriteModuleChecksum(int);
void __fastcall PogoDbReadModuleChecksum();
void __fastcall PogoDbUpdateHistory(char *, void *);
void __fastcall PogoDbSetLogicalModuleFromName(char *);
void __fastcall PogoDbSetLogicalModule(int);
void __fastcall PogoDbReadCallGraphCallee(void *, int);
void __fastcall PogoDbReadCallGraphNode();


extern __declspec(thread) int tls_index;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_dd08;
extern __declspec(thread) int tls_dccc;
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) int tls_123f4;
extern __declspec(thread) int tls_eb4c;
extern __declspec(thread) int tls_eb48;
extern __declspec(thread) int tls_eb44;
extern __declspec(thread) int tls_eaf0;
extern __declspec(thread) int tls_eb60;
extern __declspec(thread) tagSYMBOL *tls_10814;
extern __declspec(thread) int tls_10850;
