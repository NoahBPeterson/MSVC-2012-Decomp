// Records and callees shared by the functions that work on the profile records of a call graph node.
#pragma once
#include "accessors.h"
#include "context.h"
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);
#pragma function(memcpy)

class Tuple;
struct tagSYMBOL;
struct tagBV {
    int field_0;
    unsigned char pool;                 // +0x04
};
enum tagMEMPOOL;
struct tagPGDSIMPLECOUNTRECORD {
    unsigned __int64 count;
};
union tagPGDVALUECOUNTRECORD {
    unsigned __int64 count;
    struct {
        unsigned packed;                // +0x00, twice the number of values; odd: a pointer to them
        unsigned offset;                // +0x04
    };
};

// What is known of a function from its callees. The values can be read and written only at certain times.
class BottomUpInformation {
    char field_0[0x1c];
    tagBV *ipKillDerefParamsBv;         // +0x1c
    tagBV *ipRefDerefParamsBv;          // +0x20
    char field_24[0x2c - 0x24];

    bool CanWriteRealValue();
public:
    tagBV *get_ipKillDerefParamsBv();
    tagBV *get_ipRefDerefParamsBv();
    void set_ipKillDerefParamsBv(tagBV *params)
    {
        if (CanWriteRealValue())
            ipKillDerefParamsBv = params;
    }
    void set_ipRefDerefParamsBv(tagBV *params)
    {
        if (CanWriteRealValue())
            ipRefDerefParamsBv = params;
    }
    void set_ipNoGlobalStateMods(bool value);
    void set_ipNoGlobalStateRefs(bool value);
};

#pragma pack(push, 1)
struct tagPOGOFUNCDATA {
    __int64 count;                      // +0x00
    struct tagPOGODATASET *dataSets;    // +0x08
    tagPOGODATASET *lastDataSet;        // +0x0c
    tagPOGODATASET *data;               // +0x10
    tagPGDSIMPLECOUNTRECORD *counts;    // +0x14
    int blockCount;                     // +0x18
    char field_1c[0x2c - 0x1c];
    int arcCount;                       // +0x2c
    char field_30[4];
    unsigned short simpleProbes;        // +0x34
    unsigned short valueProbes;         // +0x36
    char field_38[0x5c - 0x38];
    unsigned field_5c;                  // +0x5c
    __int64 dynamicInstructions;        // +0x60
    char field_68[4];
    unsigned short flags;               // +0x6c
};
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;             // +0x00
    tagSYMBOL *symbol;                  // +0x04
    int field_8;
    struct tagCALLEE *callees;          // +0x0c
    char field_10[0x50 - 0x10];
    BottomUpInformation bottomUp;       // +0x50
    char field_7c[0x9e - 0x7c];
    tagPOGOFUNCDATA *pogo;              // +0x9e
    char field_a2[0xc7 - 0xa2];
    unsigned path;                      // +0xc7
    unsigned combinedPath;              // +0xcb
    char field_cf[0xdb - 0xcf];
    int liveInstructions;               // +0xdb
    char field_df[0xfc - 0xdf];
    union {
        unsigned flags;                 // +0xfc
        struct {
            unsigned : 16;
            unsigned pathsDone : 1;
        };
    };
};
struct tagSYMBOL {
    char field_0[0x58];
    tagCALLGRAPHNODE *node;             // +0x58
    char field_5c[0xae - 0x5c];
    unsigned flags;                     // +0xae
};
#pragma pack(pop)

struct tagPROBEVALUES {
    unsigned count;                     // +0x00
};
struct tagPROBERECORDS {
    unsigned __int64 *values;           // +0x00
};
struct tagPROBEINFO {
    int field_0[2];
    unsigned index;                     // +0x08
    int field_c;
    tagPROBEVALUES *info;               // +0x10
    tagPROBERECORDS *records;           // +0x14
    tagPROBERECORDS *hits;              // +0x18
    int field_1c[2];
    unsigned char flags;                // +0x24
    char field_25[0x30 - 0x25];
    unsigned __int64 total;             // +0x30
};
struct tagPOGODATASET {
    tagPOGODATASET *next;               // +0x00
    tagCALLGRAPHNODE *node;             // +0x04
    unsigned path;                      // +0x08
    int field_c;
    __int64 count;                      // +0x10
    __int64 *arcs;                      // +0x18
    __int64 *blocks;                    // +0x1c
    unsigned field_20;                  // +0x20
    int field_24;
    __int64 dynamicInstructions;        // +0x28
    int liveInstructions;               // +0x30
    tagPROBEINFO *values;               // +0x34
    tagPGDSIMPLECOUNTRECORD *counts;    // +0x38
    int field_3c;
    tagBV *callers;                     // +0x40
    int field_44;                       // +0x44
    char field_48[0x52 - 0x48];
    unsigned char flags;                // +0x52
};

struct tagCALLSITE {
    tagCALLSITE *next;                  // +0x00
    int field_4;
    unsigned pathOffset;                // +0x08
};
struct tagCALLEE {
    tagCALLEE *next;                    // +0x00
    int field_4[2];
    tagCALLGRAPHNODE *node;             // +0x0c
    tagCALLSITE *sites;                 // +0x10
};

struct tagPGDVALUEDATARECORD {
    unsigned __int64 value;             // +0x00
    unsigned __int64 count;             // +0x08
};
struct tagPGDFUNCRECORD {
    char field_0[8];
    unsigned short simpleProbes;        // +0x08
    char field_a[2];
    unsigned short valueProbes;         // +0x0c
    unsigned short valueCount;          // +0x0e
    char field_10[4];
    unsigned char flags;                // +0x14
    char field_15[0x3c - 0x15];
    unsigned short newSimpleProbes;     // +0x3c
};

struct tagSWITCHCASE {
    int field_0;
    int label;                          // +0x04
    unsigned __int64 count;             // +0x08
    tagSWITCHCASE *next;                // +0x10
};
struct tagARC {
    char field_0[0x14];
    int probeIndex;                     // +0x14
    tagPROBEINFO *probe;                // +0x18
};
struct tagARCLIST {
    tagARC *arc;                        // +0x00
    int field_4;
    tagARCLIST *next;                   // +0x08
};
struct tagCALLINFO {
    char field_0[8];
    short index;                        // +0x08
    char field_a[0x14 - 0xa];
    unsigned char argument;             // +0x14
    char field_15;
    unsigned short flags;               // +0x16
};
struct tagBLOCKINFO {
    unsigned short instructions;        // +0x00
    tagARCLIST *arcs;                   // +0x04
    union {
        tagPROBEINFO *probe;            // +0x08, of a switch (kind 2)
        tagCALLINFO *call;              // +0x08, of a call (kind 0)
    };
    char field_c[0x18 - 0xc];
    int kind;                           // +0x18
    int field_1c;
    tagSWITCHCASE *cases;               // +0x20
};
#pragma pack(push, 4)
struct tagBLOCK {
    tagBLOCK *next;                     // +0x00
    char field_4[0x24 - 4];
    tagBLOCKINFO *info;                 // +0x24
    char field_28[0xd0 - 0x28];
    __int64 count;                      // +0xd0
};
#pragma pack(pop)
struct tagFLOWGRAPH {
    tagBLOCK *blocks;                   // +0x00
};

// The probe counts of the function being read, and its record in the profile database.
struct PogoProbeCounts {
    char field_0[0x28];
    unsigned short valueCount;          // +0x28
    char field_2a[0x32 - 0x2a];
    unsigned short valueProbes;         // +0x32
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlledBase {
public:
    T value;
    const T operator+=(T);
};
template<class T, class V> class AccessControlled : public AccessControlledBase<T, V> {};
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoOptDeadFunc;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoNotOptEditedFunc;

extern AccessControlled<__int64, ValidateNoWorkerWrite> PogoPrepTotalDynInst;

extern AccessControlled<unsigned long, ValidateNoWorkerWrite> PogoPrepNodeCount;
extern AccessControlled<tagCALLGRAPHNODE **, ValidateNoWorkerWrite> g_103fa260; // the nodes, PogoPrepNodeCount of them
extern AccessControlled<tagPOGODATASET *, ValidateNoWorkerWrite> PogoDataSetsFreeList;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoIncrementalAllowed;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> PogoPGDName;

extern "C" {
__declspec(dllimport) unsigned long __stdcall PogoDbStreamQueryCb(int, void *);
__declspec(dllimport) void __stdcall PogoDbStreamAppend(int, void *, int);
__declspec(dllimport) void __cdecl free(void *);
}
__declspec(noreturn) void __cdecl fatal(int, ...);
char *getmem(unsigned, unsigned);
void SbvFree(tagBV *);
void PogoInlinePruneBadPICallSites();
void PogoInlineUndoPartialInlinee(tagSYMBOL *);
void PogoPrepCombineDataSetsOnPath(tagCALLGRAPHNODE *, unsigned, unsigned);
void PogoPrepDynamicInfoDataSet(tagCALLGRAPHNODE *, tagPOGODATASET *);
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvFreeList(tagBV *);
tagPROBEINFO *PogoAnnotateValueOpFromPool(Tuple *, __int64, unsigned, int);
unsigned PogoInlineFoldableNum(tagCALLGRAPHNODE *, short, short);
void PogoInlineUndoPartialInlineDS(tagCALLGRAPHNODE *, tagPOGODATASET *);
tagPOGODATASET *PogoPrepLocateDataSet(tagCALLGRAPHNODE *, unsigned long);
tagPGDVALUEDATARECORD *PogoPrepReadValueCountAux(tagPGDVALUECOUNTRECORD *, unsigned *);
void PogoValReadValueCountsEx(tagPROBEINFO **);
void PogoPrepAddDataSetArcs(tagSYMBOL *, tagFLOWGRAPH *, tagPOGODATASET *);
tagPOGODATASET *PogoPrepCopyDataSet(tagCALLGRAPHNODE *, tagPOGODATASET *, unsigned);
void PogoPrepAddDataSet(tagCALLGRAPHNODE *, tagPOGODATASET *, tagPOGODATASET *);
void PogoPrepMergeValueInfo(tagPROBEINFO *, tagPROBEINFO *);
void PogoPrepMergePGDDataSet(tagCALLGRAPHNODE *, tagPOGODATASET *, tagPOGODATASET *);
int PogoPrepGetCombinedValueInfoSize(tagPROBEINFO *, tagPROBEINFO *);
tagPOGODATASET *PogoPrepAllocateDataSet(tagCALLGRAPHNODE *, unsigned long);
tagPROBEINFO *PogoPrepCopyValueInfo(tagPROBEINFO *);
tagPGDSIMPLECOUNTRECORD *PogoPrepCreatePGDDataSet(tagCALLGRAPHNODE *);
void PogoPrepComputeStaticLiveInstDS(tagCALLGRAPHNODE *, tagPOGODATASET *);
int PogoInlineOverhead(tagCALLGRAPHNODE *, tagCALLGRAPHNODE *);
void PogoPrepMergeSimpleProbes(unsigned short, tagPGDSIMPLECOUNTRECORD *, tagPGDSIMPLECOUNTRECORD *,
                               tagPGDVALUECOUNTRECORD **, tagPGDVALUECOUNTRECORD **);
void PogoPrepMergeValueProbes(unsigned short, tagPGDVALUECOUNTRECORD *, tagPGDVALUECOUNTRECORD *, int);

CHECKED_READ(node)
CHECKED_READ(pogo)
CHECKED_READ(valueCount)
CHECKED_READ(valueProbes)

static __forceinline void AllocateValues(tagPROBEINFO *info, unsigned count)
{
    info->records->values = (unsigned __int64 *)getmem(0x14, count * sizeof(__int64));
    info->hits->values = (unsigned __int64 *)getmem(0x14, count * sizeof(__int64));
}

static __forceinline void CopyValues(tagPROBEINFO *into, tagPROBEINFO *from)
{
    unsigned count = from->info->count;
    memcpy(into->records->values, from->records->values, count * sizeof(__int64));
    memcpy(into->hits->values, from->hits->values, count * sizeof(__int64));
    into->info->count = count;
}
