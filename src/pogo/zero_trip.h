// Types of the functions around the zero-trip test, as far as they use them.
#include "context.h"
#pragma once
struct tagSYMBOL;
struct tagCALLGRAPHNODE;
class Tuple;
struct tagCALLGRAPHEDGE;

struct tagCALLGRAPHCALLSITE {
    int field_0[2];
    int count;                           // 8, -1: not known
};

struct tagFUNC {
    int field_0[0x12];
    int firstLine;                       // 0x48
    int field_4c[3];
    tagCALLGRAPHNODE *node;              // 0x58
};

// Where the probe's code came from.
struct tagPOGOCALLSITE {
    int field_0;
    tagFUNC **inlinee;                   // 4, null: the function itself
};

struct tagPROBEINFO {
    tagPOGOCALLSITE *site;               // 0
    int type;                            // 4, what is counted
    unsigned counter;                    // 8, the first of its counters
    int field_c;
    int number;                          // 0x10, of a call: which one in its function; of a branch: its type
    union {
        int indirect;                    // 0x14, of a call
        struct {
            unsigned char copied;        // 0x14, of a branch: 1 for the test above the loop
            unsigned char field_15;
            unsigned short flags_16;
        };
    };
    char pad_18[8];
    Tuple *values[4];                    // 0x20, where the counting code keeps what it needs
    char pad_30[0x18];
    unsigned char copies;                // 0x48
    unsigned char flags_49;              // 0x49
};

enum { PROBE_SWITCH = 4, PROBE_EXCEPT = 9, PROBE_CALL = 0x12, PROBE_LOOP = 0x14 };
enum _pogo_probe_type { PPT_LOOP = 6 };
enum { CALL_8 = 8 };
enum { KIND_CALL = 0xe, KIND_INTRINSIC = 0x12, KIND_PROBE = 0x14 };
enum { OPPROBE = 0x58f, OP_56E = 0x56e, OP_571 = 0x571, OP_573 = 0x573, OP_57E = 0x57e };

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &o) : bits(o.bits) {}
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;                          // 8
    unsigned char kind;                  // 0xc
    unsigned char flags;                 // 0xd
    char pad_e[0xa];
    Tuple *prev;                         // 0x18
    int field_1c;
    unsigned short line;                 // 0x20
    char pad_22[6];
    tagPROBEINFO *probe;                 // 0x28
    char pad_2c[0x1c];
    unsigned short intrinsic;            // 0x48

    static tagSYMBOL *__fastcall GetCallFeSym(Tuple *);
    static Tuple *__fastcall FindPrevBB(Tuple *, unsigned char kind);
    static Tuple *__fastcall FindPrevInstrBB(Tuple *);
    static Tuple *__fastcall MakeProbeWithInfo(tagPROBEINFO *);
    static void __fastcall InsertBefore(Tuple *, Tuple *);
};

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                        // 0x1c
    Tuple *last;                         // 0x20
};

template<class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

extern const TupleType g_103fa1f0;

enum POGOBRANCHSTATUS { PBS_0 = 0 };
enum POGOBRANCHTYPE { PBT_0 = 0 };
enum POGOARCTYPES { ARC_0 = 0 };
struct tagPOGOBRANCHINFO;
tagPROBEINFO *__fastcall PogoAllocProbeInfoFromPool(_pogo_probe_type, int);
void __fastcall PogoSetBranchStatusDammit(tagPROBEINFO *, POGOBRANCHSTATUS);
POGOBRANCHSTATUS __fastcall PogoGetBranchStatus(tagPROBEINFO *);
Tuple *__fastcall PogoMakeProbeTmpVar(TupleType);
int __fastcall PogoIsProbeableLoopBranch(Tuple *);
int __fastcall PogoZTripBranchIsDead(Tuple *);
int __fastcall PogoIsCallProbe(unsigned);
void __fastcall PogoSetBranchCount(Tuple *, POGOARCTYPES, __int64);
tagPOGOBRANCHINFO *__fastcall PogoLookupBranchInfoFromData(tagPOGOCALLSITE *, unsigned, unsigned, POGOBRANCHTYPE);

int __cdecl PogoPrint(int, const char *, ...);

tagCALLGRAPHEDGE *__fastcall PogoCgFindCallGraphCallee(tagCALLGRAPHNODE *, tagSYMBOL *);
tagCALLGRAPHCALLSITE *__fastcall PogoCgFindCallGraphCallSite(tagCALLGRAPHEDGE *, unsigned);
int __fastcall PogoAllowZeroTripTest(Tuple *);
