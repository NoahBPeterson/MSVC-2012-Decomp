// Reads back what the instrumented build wrote about the call graph into the profile database.
#include "fesymbol.h"
#include "accessors.h"

struct tagCALLGRAPHNODE;
enum tagMEMPOOL;
enum { POOL_READ = 8, POOL_POGO = 0x14 };               // tagMEMPOOL values

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
    T value;
public:
    __forceinline operator T() const { return value; }
};

struct FoldedParam { int field_0[2]; };
// What inlining a call would save, in the compiler and in the database.
struct tagINLSAVINGS {
    int field_0;
    unsigned params;                                    // 0x4
    int field_8[2];
    int field_10;                                       // 0x10
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    FoldedParam param[1];                               // 0x24
};
struct SavingsRecord {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    unsigned params;                                    // 0x18
    FoldedParam param[1];                               // 0x1c
};
struct CalleeRecord {
    int field_0;
    int number;                                         // 0x4  of the call site, from 1
    unsigned path;                                      // 0x8
    int field_c;
    SavingsRecord *savings;                             // 0x10
};
struct NodeRecord {
    unsigned long symbol;                               // 0x0
    unsigned char isHot : 1;                            // 0x4
    char field_5[7];
    unsigned id;                                        // 0xc
    unsigned field_10;                                  // 0x10
    unsigned field_14;                                  // 0x14
    unsigned field_18;                                  // 0x18
};

struct tagCALLGRAPHCALLSITE {
    tagCALLGRAPHCALLSITE *next;
    tagINLSAVINGS *savings;                             // 0x4
    unsigned path;                                      // 0x8
    unsigned short number;                              // 0xc
};
struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;
    char field_4[0xc];
    tagCALLGRAPHCALLSITE *sites;                        // 0x10
    unsigned char flags;                                // 0x14
};
struct PogoNodeData {
    char field_0[0x18];
    unsigned callees;                                   // 0x18
    char field_1c[0x1c];
    tagSYMBOL **symbols;                                // 0x38
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    char field_4[8];
    tagCALLGRAPHEDGE *callees;                          // 0xc
    char field_10[0x8e];
    PogoNodeData *data;                                 // 0x9e
    char field_a2[0x25];
    unsigned id;                                        // 0xc7
    unsigned field_cb;                                  // 0xcb
    char field_cf[4];
    unsigned field_d3;                                  // 0xd3
    unsigned field_d7;                                  // 0xd7
    char field_db[0x21];
    union {
        unsigned flags;                                 // 0xfc
        struct {
            unsigned field_fc : 12;
            unsigned isHot : 1;
            unsigned field_fd : 19;
        };
    };
};
#pragma pack(pop)
enum { NODE_READABLE = 0x2000, NODE_SHARED_NAME = 0x10000 };    // in tagCALLGRAPHNODE::flags
enum { EDGE_BACK = 1 };                                         // in tagCALLGRAPHEDGE::flags
const unsigned NO_PATH = ~0U;

extern "C" {
__declspec(dllimport) void __stdcall PogoDbOpenCallGraph(unsigned *);
__declspec(dllimport) NodeRecord *__stdcall PogoDbReadCallGraphNode(NodeRecord *);
__declspec(dllimport) CalleeRecord *__stdcall PogoDbReadCallGraphCallee(CalleeRecord *, NodeRecord *);
__declspec(dllimport) void __stdcall PogoDbCloseCallGraph();
void *__cdecl memcpy(void *, const void *, unsigned);
}
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoIncrementalAllowed;
char *getmem(unsigned, unsigned);
void freemem(tagMEMPOOL);
tagSYMBOL *PogoCgMapPogoSymIdToSsr(unsigned long);
tagCALLGRAPHEDGE *PogoCgFindCallGraphCallee(tagCALLGRAPHNODE *, tagSYMBOL *);
tagCALLGRAPHCALLSITE *PogoCgFindCallGraphCallSite(tagCALLGRAPHEDGE *, unsigned);

static __forceinline int Bit(unsigned flags, int at)
{
    int found = flags >> at & 1;
    if (found)
        found = 1;
    return found;
}
static __forceinline bool HasProfile(tagSYMBOL *symbol)
{
    tagCALLGRAPHNODE *node = symbol->node;
    return node && !(node->flags & NODE_SHARED_NAME) && (node->flags & NODE_READABLE);
}
// The call sites of a node are numbered from 1.
static __forceinline int IndexOf(int number)
{
    __assume(number != 0x7fffffff);
    return number - 1;
}
static __forceinline tagSYMBOL *Called(tagCALLGRAPHNODE *caller, int number)
{
    if (IndexOf(number) >= 0 && (unsigned)IndexOf(number) < caller->data->callees)
        return caller->data->symbols[IndexOf(number)];
    return 0;
}

// @ 0x10209990 forced shrinkwrap off
void PogoCgReadPGDCallgraphInfo()
{
    unsigned nodes;
    PogoDbOpenCallGraph(&nodes);
    for (NodeRecord *record = PogoDbReadCallGraphNode(0); record; record = PogoDbReadCallGraphNode(record)) {
        tagSYMBOL *symbol = PogoCgMapPogoSymIdToSsr(record->symbol);
        if (!symbol || !Bit(symbol->bits, 15))
            continue;
        if (!HasProfile(symbol))
            continue;
        tagCALLGRAPHNODE *node = symbol->node;
        __assume(node != 0);
        unsigned last = 0;
        if (Ltcg) {
            node->field_d3 = record->field_14;
            node->field_d7 = record->field_18;
            node->field_cb = record->field_10;
            unsigned hot = record->isHot;
            node->isHot = hot;
            for (CalleeRecord *callee = PogoDbReadCallGraphCallee(0, record); callee;
                 callee = PogoDbReadCallGraphCallee(callee, record)) {
                tagSYMBOL *called = Called(node, callee->number);
                if (!called)
                    continue;
                tagCALLGRAPHEDGE *edge = PogoCgFindCallGraphCallee(node, called);
                if (!edge)
                    continue;
                tagCALLGRAPHCALLSITE *site = PogoCgFindCallGraphCallSite(edge, callee->number);
                if (!site)
                    continue;
                if (callee->savings) {
                    tagINLSAVINGS *savings = (tagINLSAVINGS *)getmem(POOL_POGO, 0x24 + callee->savings->params * sizeof(FoldedParam));
                    savings->field_10 = callee->savings->field_0;
                    savings->field_14 = callee->savings->field_4;
                    savings->field_18 = callee->savings->field_8;
                    savings->field_1c = callee->savings->field_c;
                    savings->field_20 = callee->savings->field_10;
                    savings->field_0 = callee->savings->field_14;
                    savings->params = callee->savings->params;
                    if (savings->params)
                        memcpy(savings->param, callee->savings->param, savings->params * sizeof(FoldedParam));
                    site->savings = savings;
                } else
                    site->savings = 0;
            }
        }
        if (PogoIncrementalAllowed) {
            node->id = record->id;
            for (tagCALLGRAPHEDGE *edge = node->callees; edge; edge = edge->next)
                for (tagCALLGRAPHCALLSITE *site = edge->sites; site; site = site->next)
                    if (site->number > last)
                        last = site->number;
            if ((node->flags & NODE_READABLE) && last) {
                CalleeRecord **callees = (CalleeRecord **)getmem(POOL_READ, (last + 1) * sizeof(CalleeRecord *));
                for (CalleeRecord *callee = PogoDbReadCallGraphCallee(0, record); callee;
                     callee = PogoDbReadCallGraphCallee(callee, record))
                    if ((unsigned)callee->number <= last)
                        callees[callee->number] = callee;
                for (tagCALLGRAPHEDGE *edge = node->callees; edge; edge = edge->next) {
                    if (edge->flags & EDGE_BACK)
                        continue;
                    for (tagCALLGRAPHCALLSITE *site = edge->sites; site; site = site->next) {
                        CalleeRecord *callee = callees[site->number];
                        if (callee)
                            site->path = callee->path;
                        else
                            site->path = NO_PATH;
                    }
                }
                freemem((tagMEMPOOL)POOL_READ);
            }
        }
    }
    if (PogoIncrementalAllowed)
        PogoDbCloseCallGraph();
}
