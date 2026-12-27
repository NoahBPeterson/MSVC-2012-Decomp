// build: ltcg
// Gives every tuple of a function that Pogo counts its probe information and its number. The numbers have to come out the
// same when the program is instrumented and when it is optimised.
#include "context.h"
struct tagSYM;
struct tagSYMBOL;
struct tagPROBEINFO;
struct tagCALLGRAPHNODE;

enum {
    KIND_CALL = 0x0e,
    KIND_BRANCH = 0x11,
    KIND_INTRINSIC = 0x12,
    KIND_PRAGMA = 0x14,
    KIND_LABEL = 0x1a
};
enum { TUPLE_IS_INSTR = 1 };
enum {
    OP_ASSIGN = 0x50d,
    OP_VALUE_FIRST = 0x534,     // the operations whose value is profiled: divisions and remainders
    OP_VALUE_LAST = 0x536,
    OP_CATCHRET = 0x548,
    OP_549 = 0x549,             // does not get this far
    OP_54A = 0x54a,
    OP_BRANCH = 0x54d,
    OP_SWITCH = 0x550,
    OP_EH_56E = 0x56e,
    OP_EH_56F = 0x56f,
    OP_EH_571 = 0x571,
    OP_EH_573 = 0x573,
    OP_EH_57E = 0x57e
};
enum { INTRIN_B94 = 0xb94 };
enum _pogo_probe_type { PROBE_EXCEPT = 4, PROBE_INFO_BRANCH = 0x13, PROBE_INFO_REGION = 0x17 };
enum POGOBRANCHTYPE { PBT_0 = 0 };
enum POGOBRANCHSTATUS { PBS_NONE = 0 };

struct TupleType {
    unsigned size : 12;
    unsigned base : 5;
    unsigned : 15;
};
class Tuple {
public:
    void *vtable;
    Tuple *next;                                        // 0x4
    unsigned opcode;                                    // 0x8
    unsigned char kind;                                 // 0xc
    unsigned char flags;                                // 0xd
    unsigned short field_e;
    TupleType type;                                     // 0x10
    int field_14[3];
    unsigned short line;                                // 0x20
    unsigned short field_22;
    int field_24;
    tagPROBEINFO *probe;                                // 0x28
    int field_2c[4];
    Tuple *condition;                                   // 0x3c
    int field_40[2];
    unsigned short intrinsic;                           // 0x48

    static tagSYMBOL *GetCallFeSym(Tuple *);
    static void InsertAfter(Tuple *where, Tuple *);
    static void InsertBefore(Tuple *where, Tuple *);
    static Tuple *MakeProbeWithInfo(tagPROBEINFO *);
};

struct tagPOGOCALLSITE {
    int field_0[6];
    int *functions;                                     // 0x18
    int field_1c[2];
    int nextId;                                         // 0x24: in 16 bits, or the function is too big for a profile
    int nextValueId;                                    // 0x28
    int field_2c[2];
    unsigned short functionCount;                       // 0x34
};
struct tagPROBEINFO {
    tagPOGOCALLSITE *callsite;                          // 0x0
    int kind;                                           // 0x4   _pogo_probe_type
    unsigned id;                                        // 0x8
    int field_c;
    union {
        POGOBRANCHTYPE branchType;                      // 0x10
        int callNumber;                                 //       of a call: counted from the function's start
        Tuple *label;                                   //       of a region
    };
    union {
        unsigned char site;                             // 0x14
        int valueId;                                    //       of a call through a pointer
    };
    int flags_18;                                       // 0x18
    char field_1c[0x49 - 0x1c];
    unsigned char : 2;                                  // 0x49
    unsigned char forceInline : 1;
    unsigned char isCandidate : 1;
    unsigned char flag_10 : 1;
    unsigned char noProbes : 1;
    unsigned char : 2;
};

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0xfc];
    unsigned : 11;                                      // 0xfc
    unsigned flag_800 : 1;
    unsigned mayInline : 1;
    unsigned : 19;
};
struct tagSYMBOL {
    char field_0[0x37];
    Tuple *label;                                       // 0x37  the label tuple of a label symbol
    unsigned : 5;                                       // 0x3b
    unsigned inlineKind : 4;
    unsigned : 1;
    unsigned isInline : 1;
    unsigned : 21;
    char field_3f[0x58 - 0x3f];
    tagCALLGRAPHNODE *node;                             // 0x58
    char field_5c[0xae - 0x5c];
    unsigned flags_ae;                                  // 0xae
};
#pragma pack(pop)
enum { SYM_NO_POGO = 0x80, SYM_DONT_PROBE = 0x900 };
struct tagCALLGRAPHEDGE {
    int field_0[3];
    tagCALLGRAPHNODE *callee;                           // 0xc
};
struct tagCALLGRAPHCALLSITE {
    int field_0[2];
    int path;                                           // 0x8
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                                       // 0x1c
    Tuple *last;                                        // 0x20
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    tagSYMBOL *symbol;                                  // 0x0
    int field_4;
    tagFLOWGRAPH *graph;                                // 0x8
    int field_c[0xf];
    unsigned firstLine;                                 // 0x48
    int field_4c[0x26];
    unsigned : 26;                                      // 0xe4
    unsigned flag_4000000 : 1;
    unsigned : 5;
};
struct tagREGION {
    tagREGION *next;
    int kind;                                           // 0x4
    int field_8[7];
    tagSYMBOL *handler;                                 // 0x24
    int field_28[12];
    Tuple *entry;                                       // 0x58
};

template<class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
void assert(const unsigned short *file, int line);
char *getmem(unsigned pool, unsigned size);
int InlCallTupleIsCandidate(Tuple *, tagFUNC *, int, int, int);
void PogoAddBranchStatus(tagPOGOCALLSITE *, unsigned id, unsigned site, POGOBRANCHTYPE, POGOBRANCHSTATUS, int);
void PogoAddValueProbe(Tuple *, unsigned id);
int PogoAllocIDs(int count);
tagPROBEINFO *PogoAllocProbeInfoFromPool(_pogo_probe_type, int pool);
int PogoAllocValueIDs(int count);
int PogoAlwaysInline(tagSYMBOL *);
void PogoAnnotateCatchRet(Tuple *);
tagCALLGRAPHEDGE *PogoCgFindCallGraphCallee(tagCALLGRAPHNODE *, tagSYMBOL *);
tagCALLGRAPHCALLSITE *PogoCgFindCallGraphCallSite(tagCALLGRAPHEDGE *, unsigned);
int PogoIgnoreCallTuple(Tuple *);
int PogoLabelNeedsExceptProbe(Tuple *);
int PogoMdIsXmmCmpEq(Tuple *);
tagPROBEINFO *PogoSetBranchInfo(Tuple *, POGOBRANCHTYPE, unsigned id);
tagPROBEINFO *PogoSetCallIntrInfo(Tuple *, unsigned id);
tagPROBEINFO *PogoSetExceptInfo(Tuple *, unsigned id);
tagPROBEINFO *PogoSetValueInfo(Tuple *, unsigned id);
void PogoSwMarkSwitch(Tuple *);
void PogoTupRemoveCallAndArgs(Tuple *);

// The link looks into these for the registers they leave alone.
__declspec(noinline) int CgiIntrinProducesFlow(unsigned short intrinsic)
{
    int n = intrinsic;
    return n >= 0xa3 && (n <= 0xa7 || n == 0xaa || n == 0xd8 || (unsigned)(n - 843) <= 4);
}
__declspec(noinline) int PogoMdIntrinIsCall(unsigned short intrinsic)
{
    int n = intrinsic;
    return n == 0xd8 || n == 0xdb || n == 0x11e || n == 0x12b || (n > 0x150 && n <= 0x152);
}
__declspec(noinline) int PogoMdValueProfileOpcode(Tuple *t)
{
    unsigned op = t->opcode;
    return op >= OP_VALUE_FIRST && op <= OP_VALUE_LAST;
}
__declspec(noinline) void PogoCgDontProbe(tagSYMBOL *symbol)
{
    if (tlsContext.profileMode == 2)
        tlsContext.profileMode = 0;
    symbol->flags_ae |= SYM_DONT_PROBE;
}

static __forceinline CContext *Block()
{
    CContext *block = &tlsContext;
    __assume(block != 0);
    return block;
}

static __forceinline unsigned short Read_line(Tuple *t)
{
    unsigned short line = t->line;
    __assume(line <= 0xffff);
    return line;
}
static __forceinline unsigned short Read_intrinsic(Tuple *t)
{
    unsigned short intrinsic = t->intrinsic;
    __assume(intrinsic <= 0xffff);
    return intrinsic;
}
static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    ((unsigned &)Block()->line) = Read_line(t);
    if (Read_line(t))
        ((unsigned &)Block()->sourceLine) = Read_line(t) + func->firstLine;
}
static __forceinline int HasScalarBase(Tuple *t)
{
    int mask = (1 << t->type.base) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline unsigned IsInline(tagSYMBOL *symbol)
{
    unsigned isInline = symbol->isInline;
    __assume(isInline <= 1);
    return isInline;
}
static __forceinline int IsUnconditionalOp(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}
static __forceinline int IsRealBranch(Tuple *t)
{
    unsigned op;
    return t->condition || (op = t->opcode) == OP_BRANCH || (op > 0x5bb && !IsUnconditionalOp(op));
}
static __forceinline Tuple *MakeExceptProbe()
{
    Tuple *probe = Tuple::MakeProbeWithInfo(PogoAllocProbeInfoFromPool(PROBE_EXCEPT, 0));
    tagPROBEINFO *info = probe->probe;
    info->id = PogoAllocIDs(1);
    return probe;
}

// @ 0x10201dc0 forced recalc k1 on; reg _intrinsic$1 edx; frame align pad
void PogoAnnotateTuples(tagFUNC *func)
{
    int calls = 0;
    tagCALLGRAPHNODE *node = func->symbol->node;
    Block()->callsite->nextValueId = 1;
    Block()->callsite->nextId = 1;
    Tuple *last = func->graph->last->last;
    Tuple *next;
    for (Tuple *t = func->graph->first->first->next; t != last; t = next) {
        next = t->next;
        SetLine(func, t);
        unsigned char kind = t->kind;
        if (kind == KIND_BRANCH && IsRealBranch(t)) {
            if (t->opcode == OP_BRANCH)
                continue;
            if (PogoMdIsXmmCmpEq(t)) {
                Block()->graphChanges = 1;
                Block()->branchesSplit = 1;
            }
            PogoSetBranchInfo(t, PBT_0, PogoAllocIDs(4));
        } else if (t->opcode == OP_SWITCH) {
            PogoSwMarkSwitch(t);
        } else if (t->opcode != OP_ASSIGN && PogoMdValueProfileOpcode(t)) {
            if (HasScalarBase(t) && (unsigned short)t->type.size <= 8) {
                PogoSetValueInfo(t, PogoAllocValueIDs(2));
                PogoAddValueProbe(t, t->probe->id);
            }
        } else if (t->opcode == OP_EH_56F) {
            Tuple::InsertAfter(t, MakeExceptProbe());
        } else if (kind == KIND_PRAGMA && (t->opcode == OP_EH_573 || t->opcode == OP_EH_56E || t->opcode == OP_EH_571
                                              || t->opcode == OP_EH_57E)) {
            PogoSetExceptInfo(t, PogoAllocIDs(1));
        } else if (t->opcode == OP_CATCHRET) {
            PogoAnnotateCatchRet(t);
        } else if (kind == KIND_CALL) {
            if (PogoIgnoreCallTuple(t)) {
                if (Block()->profileMode == 2)
                    PogoTupRemoveCallAndArgs(t);
                continue;
            }
            ++calls;
            tagPROBEINFO *probe = PogoSetCallIntrInfo(t, PogoAllocIDs(4));
            probe->callNumber = calls;
            tagSYMBOL *callee = Tuple::GetCallFeSym(t);
            if (!callee) {
                probe->valueId = PogoAllocValueIDs(1);
                PogoAddValueProbe(t, probe->valueId);
            } else if (Block()->profileMode == 1 && node) {
                tagCALLGRAPHEDGE *edge = PogoCgFindCallGraphCallee(node, callee);
                if (edge) {
                    tagCALLGRAPHCALLSITE *site = PogoCgFindCallGraphCallSite(edge, calls);
                    if (PogoAlwaysInline(callee)) {
                        probe->noProbes = 1;
                    } else {
                        probe->flag_10 = edge->callee->flag_800;
                        probe->forceInline = callee->inlineKind == 5 || callee->inlineKind == 3 || IsInline(callee);
                        if (site->path != -1 && !NoCodeGenPass.value) {
                            if (edge->callee->mayInline && InlCallTupleIsCandidate(t, func, func->flag_4000000, 0, 1))
                                probe->isCandidate = 1;
                            else
                                site->path = -1;
                        }
                    }
                }
            }
        } else if (t->opcode == OP_549) {
            assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\pogo.c", 0xac7);
            _ReadWriteBarrier();
            __assume(0);                                // it does not return
        } else if (Block()->profileMode == 2 && t->opcode == OP_54A) {
            t->probe = PogoAllocProbeInfoFromPool(PROBE_INFO_REGION, 0);
            for (tagREGION *region = ((tagREGION *&)Block()->tries); region; region = region->next) {
                if (region->kind == 2 && region->entry == t) {
                    t->probe->label = region->handler->label;
                    break;
                }
            }
        } else if (kind == KIND_INTRINSIC) {
            unsigned short intrinsic = t->intrinsic;
            int id = intrinsic;
            if ((unsigned short)id == INTRIN_B94) {
                PogoSetExceptInfo(t, PogoAllocIDs(1));
                t->probe->flags_18 |= 8;
            } else if (PogoMdIntrinIsCall(intrinsic) || CgiIntrinProducesFlow(intrinsic)) {
                if (CgiIntrinProducesFlow(intrinsic))
                    Block()->graphChanges = 1;
                ++calls;
                PogoSetCallIntrInfo(t, PogoAllocIDs(4))->callNumber = calls;
            }
        } else if (kind == KIND_LABEL) {
            if (PogoLabelNeedsExceptProbe(t)) {
                Tuple::InsertBefore(t, MakeExceptProbe());
                Tuple::InsertAfter(t, MakeExceptProbe());
            }
        }
    }

    Block()->callsite->functionCount = 0x3d;
    Block()->callsite->functions = (int *)getmem(0, Block()->callsite->functionCount * 4);
    if (Block()->profileMode == 1) {
        for (Tuple *t = func->graph->first->first; t; t = t->next) {
            if (t->flags & TUPLE_IS_INSTR) {
                tagPROBEINFO *probe = t->probe;
                if (probe && probe->kind == PROBE_INFO_BRANCH)
                    PogoAddBranchStatus(probe->callsite, probe->id, probe->site, probe->branchType, PBS_NONE, 0);
            }
        }
    }
    tagPOGOCALLSITE *site = Block()->callsite;
    if ((unsigned short)site->nextId != site->nextId || (unsigned short)site->nextValueId != site->nextValueId) {
        Block()->profileMode = 0;
        tagSYMBOL *symbol = func->symbol;
        PogoCgDontProbe(symbol);
        symbol->flags_ae |= SYM_NO_POGO;
    }
}
