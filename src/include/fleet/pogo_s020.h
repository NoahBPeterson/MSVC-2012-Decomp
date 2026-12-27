// src/include/pogo.h as fleet session s020 wrote it; its files build with this one
// Types and names from pogo.obj. The layouts are read off the code of 17.00.61030.
#pragma once
#include "fleet/tuple_s020.h"

struct tagFUNC;
struct tagSYMBOL;
struct tagMOD;
struct tagPGDFUNCRECORD;
struct tagPROBEINFO;
struct tagPROBELABELINFO;
struct tagPOGOBRANCHINFO;
struct tagPOGOCALLSITE;
struct tagBLOCK;
struct tagARC;
struct _iobuf;
class ValidateNoWorkerWrite;

// The status of a branch as recorded in a probe.
enum POGOBRANCHSTATUS {
    POGOBRANCHSTATUS_NONE = 0,
    POGOBRANCHSTATUS_FIRST = 1,
    POGOBRANCHSTATUS_SECOND = 2,
    POGOBRANCHSTATUS_THIRD = 3,
    POGOBRANCHSTATUS_FORCED = 4,
    POGOBRANCHSTATUS_UNKNOWN = 6,
};

// What kind of probe an entry point carries.
enum POGO_PROBE_FLAVORS {
    POGO_PROBE_FLAVOR_NONE = 0,
    POGO_PROBE_FLAVOR_ONE = 1,
};

// The type of a probe info record; the number is its pool and its kind.
enum _pogo_probe_type {
    POGO_PROBE_EXCEPT = 4,
    POGO_PROBE_CALL_INTRINSIC = 0x12,
    POGO_PROBE_SWITCH = 0x13,
    POGO_PROBE_VALUE = 0x14,
};

enum POGOCALLPROBETYPES {
    POGOCALLPROBE_FIRST = 1,
};

enum POGOARCTYPES {
    POGOARC_FIRST = 0,
};

enum POGOBRANCHTYPE {
    POGOBRANCH_FIRST = 0,
};

// The part of the compiler's state that pogo.obj keeps for the current function.
struct tagPOGOFUNCTION {
    unsigned char field_0[0x20];
    unsigned *callProbes;                           // 0x20, indexed by call site
    int nextID;                                     // 0x24
    int nextValueID;                                // 0x28
};

struct tagPROBEINFO {
    tagPOGOFUNCTION *function;                      // 0
    _pogo_probe_type type;                          // 4
    unsigned value;                                 // 8
    unsigned field_c;
    unsigned field_10;
    unsigned char field_14;
    unsigned char field_15;
    unsigned short field_16;
    unsigned char field_18[8];
    unsigned field_20;                              // 0x20
    void *field_24;                                 // 0x24
    unsigned field_28;
    unsigned field_2c;
    unsigned char field_30[0x19];                   // 0x30 .. 0x48
    unsigned char field_49;                         // 0x49
    unsigned char field_4a;                         // 0x4a
    unsigned char field_4b[0x9c];                   // 0x4b .. 0xe6
    unsigned char flags_e7[2];                      // 0xe7
    unsigned char field_e9[0x15];                   // 0xe9 .. 0xfd
    unsigned char flags_fe;                         // 0xfe
    unsigned char field_ff;
};

struct tagPROBELABELINFO {
    unsigned low;
    unsigned high;
};

// The symbol a probe temporary is attached to.
struct tagPogoTmpSymbol {
    unsigned char field_0[0xa];
    unsigned char flags_a;
};

struct tagSegOwner {
    unsigned char field_0[0x38];
    int field_38;
};

struct tagSym2 {
    unsigned char field_0[0xc];
    unsigned char kind;
    unsigned char field_d[0x17];
    tagSym2 *field_24;
};

struct tagSymName {
    unsigned char field_0[4];
    struct tagSymNameInner *inner;          // 4
};

struct tagSymNameInner {
    unsigned char field_0[4];
    const char *text;                       // 4
};

struct tagPOGOBRANCHINFO {
    unsigned char field_0[0xc];
    POGOBRANCHSTATUS status;                        // 0xc
};

struct tagSYMBOL {
    unsigned char field_0[8];
    tagMOD *field_8;                                // 8
    unsigned char field_c[0x4c];
    tagPROBEINFO *probeInfo;                        // 0x58
    unsigned flags_5c;                              // 0x5c
    unsigned char field_60[0x4e];
    unsigned char flags_ae[4];                      // 0xae, unaligned in the original
};

struct tagFUNC {
    tagSYMBOL *symbol;                              // 0
    unsigned char field_4[4];
    Tuple **field_8;                                // 8
};

struct tagARC {
    tagARC *field_0;
    unsigned char field_4[8];
    int field_c;
};

struct tagBLOCK {
    int field_0;
    unsigned char field_4[8];
    tagARC *arc;                                    // 0xc
};

struct tagPogoNode {
    unsigned char field_0[4];
    Tuple *field_4;
    unsigned char field_8[0x10];
    Tuple *field_18;
};

struct tagPogoOwner {
    unsigned char field_0[0x20];
    tagPogoNode *field_20;
};

struct tagLOOP {
    unsigned char field_0[0xc];
    tagPogoOwner *field_c;
    int field_10;
    unsigned char field_14[4];
    tagPogoOwner *field_18;
};

// The compiler's counters and switches.
template <class T, class V> class AccessControlled {
public:
    T value;
};

extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> PogoLogFilename;
extern AccessControlled<_iobuf *, ValidateNoWorkerWrite> PogoLogFile;

extern "C" volatile TupleType g_103fa1f4;          // the default tuple type of a probe temporary

extern const unsigned char TupCCInverse[];         // the inverse of each condition code
extern const unsigned char TupCCUnsigned[];        // the unsigned form of each condition code

extern __declspec(thread) tagPOGOFUNCTION *volatile tls_107c0;
extern __declspec(thread) int tls_10754;
extern __declspec(thread) struct tagPogoStats *tls_850;

struct tagPogoStats {
    unsigned char field_0[0x394];
    unsigned char flags_394;
};

// Functions this object calls.
char *__fastcall getmem(unsigned pool, unsigned size);
POGO_PROBE_FLAVORS __fastcall PogoProbeFlavorEntry(tagSYMBOL *symbol);
tagPOGOBRANCHINFO *__fastcall PogoLookupBranchInfoFromData(tagPOGOCALLSITE *site, unsigned a, unsigned b, POGOBRANCHTYPE type);
tagPGDFUNCRECORD *__fastcall PogoLocateFunction(tagSYMBOL *symbol, int a, tagMOD *mod);
void __fastcall PogoExpandValueProbes(tagFUNC *func);
void __fastcall PogoRemoveProbes(tagFUNC *func);
void __fastcall PogoRemoveIllegalTuples(tagFUNC *func);
tagPROBEINFO *__fastcall PogoAllocProbeInfoFromPool(_pogo_probe_type type, int pool);
void __fastcall PogoAnnotateBranchInfo(tagPROBEINFO *info, __int64 a, __int64 b);
tagPOGOBRANCHINFO *__fastcall PogoLookupBranchInfo(tagPROBEINFO *info);
int __fastcall CgiIntrinProducesFlow(unsigned short opcode);
int __fastcall PogoQueryMDSProbes();
int __fastcall PogoAlwaysInline(tagSYMBOL *symbol);
int __fastcall PogoBranchInverted(Tuple *t);
int __fastcall PogoValReadValueCounts(tagFUNC *func);
void __fastcall PogoReadPBI();
int __fastcall PogoReadSimpleProbes();
int __fastcall PogoGetCallInfoCount(tagPROBEINFO *info, POGOCALLPROBETYPES type, __int64 *count);
void __fastcall PogoSetBranchInfoCount(tagPROBEINFO *info, POGOARCTYPES arc, __int64 count);
void __fastcall PogoPlaceScaleProbes(Tuple *a, Tuple *b);

// The original calls these through c2's own import table, whose names are undecorated C names.
// c2 imports these as C functions; the @0 in the symbol name is how a C import is spelled.
// The import slots for the two database calls (the original jumps through them).
extern "C" void (*g_103040a8)();
extern "C" void (*g_103040c0)();
extern "C" __declspec(dllimport) char *__cdecl strstr(const char *text, const char *pattern);
extern "C" __declspec(dllimport) int __cdecl vfprintf(void *file, const char *format, char *args);
