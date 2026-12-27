// src/pogo/pogo.h as fleet session s021 wrote it; its files build with this one
// Types and declarations for pogo.obj (the profile-guided optimisation support).
#pragma once
#include "fleet/tuple_s021.h"
#include "context.h"

struct tagFUNC;
struct BuiNoReturn {
    int field_0;
    bool __thiscall get_ipIsNoReturn();
};
struct BuiPrefix { int field_0[0x14]; };
struct BottomUpInformation : BuiPrefix, BuiNoReturn {
};
#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0[8];
    unsigned char field_20;                             // 0x20
    unsigned char pad21[0x13];                          // 0x21..0x33
    unsigned char field_34;                             // 0x34
    unsigned char pad35[6];                             // 0x35..0x3a
    unsigned int field_3b;                              // 0x3b
    unsigned char pad3f[0x19];                          // 0x3f..0x57
    BottomUpInformation *bui;                           // 0x58
};
#pragma pack(pop)
struct tagSYMLIST;
struct tagPROBEINFO;
struct tagPOGOCALLSITE;
struct tagPOGOBRANCHINFO;
struct tagLOOP;
struct PogoCounts;

enum POGOBRANCHTYPE { PBT_UNKNOWN = 0 };
enum POGOBRANCHSTATUS { PBS_UNKNOWN = 0 };
enum POGOCALLPROBETYPES { PCP_UNKNOWN = 0 };
enum POGOARCTYPES { PAT_UNKNOWN = 0 };

// A branch's probe information, as kept on the tuple (Tuple::field_28).
struct tagPOGOBRANCHPROBE {
    tagPOGOCALLSITE *callsite;                      // 0x0
    int field_4;
    unsigned probeId;                               // 0x8
    int field_c;
    POGOBRANCHTYPE type;                            // 0x10
    char field_14;
    char field_15;                                  // 0x15
};

extern const char TupCCInverse[];
extern const char TupCCReverse[];

int  __fastcall PogoIsProbeableLoopBranch(Tuple *);
tagPOGOBRANCHINFO *__fastcall PogoLookupBranchInfoFromData(tagPOGOCALLSITE *, unsigned, unsigned, POGOBRANCHTYPE);
int  __fastcall PogoBranchStatusIsLive(POGOBRANCHSTATUS);
int  __fastcall PogoGetProfileCount(unsigned, __int64 *);
void __fastcall SduRemoveTuple(Tuple *);
int  __fastcall PogoBranchInverted(Tuple *);
tagPOGOBRANCHINFO *__fastcall PogoLookupBranchInfo(tagPROBEINFO *);
void __fastcall PogoAddBranchStatus(tagPOGOCALLSITE *, unsigned, unsigned, POGOBRANCHTYPE, POGOBRANCHSTATUS, int);
void __fastcall PogoEarlyBailout(tagFUNC *);
int  __fastcall InlMightInlineEntry(tagSYMBOL *, tagSYMBOL *);
void __fastcall PogoCgWriteCallGraph();
void __fastcall PogoCloseDatabase();
char *__fastcall getmem(unsigned, unsigned);
template <class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
struct _iobuf;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<_iobuf *, ValidateNoWorkerWrite> PogoLogFile;
extern "C" void __declspec(dllimport) __stdcall PogoDbCloseFunction();

struct tagPROBEINFO {
    tagPOGOCALLSITE *callsite;                      // 0
    int field_4;
    unsigned field_8;                               // 8
    int field_c;
    int field_10;                                   // 0x10
    unsigned char field_14;                         // 0x14
    int field_18[0xc];
    unsigned char field_48;                         // 0x48
};

struct tagPOGOBRANCHINFO {
    int field_0[3];
    POGOBRANCHSTATUS status;                        // 0xc
};

extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

// The two halves of the function's PGO data, as kept in tagFUNC::field_8.
struct PogoListHead {
    int field_0;
    Tuple *first;                                       // 0x4
};
struct PogoFuncPart0 {
    int field_0[7];
    PogoListHead *head;                                 // 0x1c
};
struct PogoFuncPart4 {
    int field_0[8];
    Tuple *end;                                         // 0x20
};
struct PogoFuncInner {
    PogoFuncPart0 *field_0;
    PogoFuncPart4 *field_4;
};
struct FuncFlags {
    int field_0[0x3f];
    int flags;                                          // 0xfc
};

struct tagFUNC {
    void *field_0;
    int field_4;
    PogoFuncInner *field_8;
};

// A probe's data, as kept on a tuple (Tuple::field_28).
struct PogoProbeData {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    Tuple *field_1c;
    void *field_20;
    int field_24;
    union { void *field_28; __int64 nonreturn; };       // 0x28
    int field_30[6];
    unsigned char field_48;
    unsigned char field_49;                             // 0x49
};

struct PogoCountTable {
    __int64 counts[1];                                  // 0
};
struct PogoCounts {
    int field_0[7];
    PogoCountTable *table;                              // 0x1c
};
