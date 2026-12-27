// The end of the bottom-up pass over the call graph: with a profile, reads it, decides what to inline and lays out the
// functions.
#include "context.h"
struct tagSYMBOL;
struct tagCALLGRAPHNODE;

struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;
    int field_4[2];
    tagCALLGRAPHNODE *callee;                           // 0xc
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    tagSYMBOL *symbol;                                  // 0x4
    int field_8;
    tagCALLGRAPHEDGE *callees;                          // 0xc
    char field_10[0xb2 - 0x10];
    unsigned char flags_b2;                             // 0xb2
    char field_b3[0xfc - 0xb3];
    union {
        unsigned flags_fc;                              // 0xfc
        struct {
            unsigned : 16;
            unsigned noDecisions : 1;
        };
    };
};
struct tagSYMBOL {
    char field_0[0x58];
    tagCALLGRAPHNODE *node;                             // 0x58
};
#pragma pack(pop)
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *symbol;
};
enum {
    CGN_12 = 0xc,               // cleared here for every node
    CGN_PROFILED = 0x100
};
enum { CGN2_NO_PARTIAL = 0x10 };

struct tagPOGOCALLSITE {
    int field_0[6];
    int *functions;                                     // 0x18
    int field_1c[6];
    unsigned short functionCount;                       // 0x34
};
struct tagPGDFUNCRECORD;

enum tagMEMPOOL { POOL_0 = 0, POOL_8 = 8 };
template<class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;     // 1: instrument, 2: optimise with a profile
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoAnyVirtualCallees;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoDataSetsRead;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoSkipPGOPT;
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoIncrementalAllowed;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoPagePacker;

char *getmem(unsigned pool, unsigned size);
void freemem(tagMEMPOOL);
void CgIdentifyRecursion();
void CgBottomUpOrder(int);
void LayoutRecordInvocationCounts();
int PtInlCGPathMixesSegments(tagCALLGRAPHNODE *, tagCALLGRAPHNODE *);
int PtInlCGPathMixesPrecision(tagCALLGRAPHNODE *, tagCALLGRAPHNODE *);
void PogoCreateFinalOrder(tagSYMLIST **);
void PogoCgExamineCallGraph();
void PogoCgBottomUpVirtualCallees();
extern "C" __declspec(dllimport) void __stdcall PogoDbUpdateProfileBufs();
void PogoInlineDecisions(tagCALLGRAPHNODE *);
void PogoInlinePruneCallSites();
void PogoInlinePtInlTest(tagSYMBOL *);
void PogoInlineUndoPartialInlinee(tagSYMBOL *);
void PogoLayoutPlaceProcedures();
void PogoPrepDecideLtcgLevelCodegen();
void PogoPrepDecideSizeSpeed();
void PogoPrepDynamicInfo();
void PogoPrepUpdateProfile();

// @ 0x10202c30 forced shrinkwrap off
void PogoBottomUpExit(tagSYMLIST **order)
{
    for (tagCALLGRAPHNODE *node = CGnodes.value; node; node = node->next)
        node->flags_fc &= ~CGN_12;
    CgIdentifyRecursion();
    CgBottomUpOrder(PogoMasterFlag.value == 1 || !FPogoAnyVirtualCallees.value);
    if (PogoMasterFlag.value == 1)
        PogoCreateFinalOrder(order);
    NoCodeGenPass.value = 0;
    PogoCgExamineCallGraph();
    NoCodeGenPass.value = 1;
    if (PogoMasterFlag.value != 2)
        return;

    FPogoDataSetsRead.value = 1;
    PogoCgBottomUpVirtualCallees();
    PogoCreateFinalOrder(order);
    tagSYMLIST *entry = *order;
    for (tagCALLGRAPHNODE *caller = CGnodes.value; caller; caller = caller->next) {
        for (tagCALLGRAPHEDGE *edge = caller->callees; edge; edge = edge->next) {
            tagCALLGRAPHNODE *callee = edge->callee;
            if ((callee->flags_fc & CGN_PROFILED)
                && ((callee->flags_b2 & CGN2_NO_PARTIAL) || PtInlCGPathMixesSegments(caller, callee)
                    || PtInlCGPathMixesPrecision(caller, callee)))
                PogoInlineUndoPartialInlinee(callee->symbol);
        }
    }
    if (!FPogoSkipPGOPT.value) {
        tlsContext.profileMode = 2;
        tlsContext.callsite = &(*(tagPOGOCALLSITE *)tlsContext.ownSite);
        tlsContext.callsite->functionCount = 0x3d;
        tlsContext.callsite->functions = (int *)getmem(POOL_0, tlsContext.callsite->functionCount * 4);
        if (!PogoIncrementalAllowed.value)
            PogoInlinePruneCallSites();
        PogoPrepDynamicInfo();
        for (; entry; entry = entry->next)
            if (!entry->symbol->node->noDecisions)
                PogoInlineDecisions(entry->symbol->node);
        freemem(POOL_0);
        freemem(POOL_8);
        PogoPrepDecideSizeSpeed();
        PogoPrepDecideLtcgLevelCodegen();
        if (!PogoPagePacker.value)
            PogoLayoutPlaceProcedures();
        else
            LayoutRecordInvocationCounts();
        PogoPrepUpdateProfile();
    }
    PogoDbUpdateProfileBufs();
    tlsContext.tls_10814 = 0;
    for (tagCALLGRAPHNODE *node = CGnodes.value; node; node = node->next)
        if (node->flags_fc & CGN_PROFILED)
            PogoInlinePtInlTest(node->symbol);
}
