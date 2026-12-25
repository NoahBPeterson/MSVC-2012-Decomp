// build: ltcg
// Profile-guided optimisation of the flow graph: traces, regions and separate code segments.
#include <stddef.h>

struct tagBLOCK;
struct REGIONNODE;
struct tagFUNC;
struct tagREGION;
struct tagSYMBOL;
struct tagFLOWGRAPH;
struct tagGRAPH;
struct tagGRAPHEDGE;
struct tagARC;
struct tagTRACE;
struct tagPOGOSEPCODE;
struct tagSEGMENT;

struct TupleType {
    unsigned bits;
};

// The instruction tuple. The layout is the one in include/tuple.h.
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    void *block;
    unsigned short line;
    unsigned short field_22;
    int field_24;
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;
    char pad_38[0x3c - 0x38];
    int field_3c;

    static Tuple *FindNextInstrBB(Tuple *);
    static Tuple *FindPrevLabelOrInstr(Tuple *);
    static Tuple *FindNextLabelOrInstrBB(Tuple *);
    static Tuple *FindPrevInstr(Tuple *);
    static Tuple *FindNextInstr(Tuple *);
    static Tuple *FindNextOpcodeBB(Tuple *, unsigned);
    static Tuple *FindPrevPragmaEBB(Tuple *);
    static Tuple *FindPrevLabelOrInstrBB(Tuple *);
    static int HasFallThrough(Tuple *);
    static int HasBranchLabel(Tuple *);
    static void InvertCBranch(Tuple *);
    static void ReplaceBranchTarget(Tuple *, Tuple *, int);
    static void MoveAfter(Tuple *, Tuple *);
    static Tuple *MakePragma(unsigned);
    static void InsertAfter(Tuple *, Tuple *);
    static void Remove(Tuple *, int);
    static void Free(Tuple *);
    static void Unlink(Tuple *);
    void set_region(tagREGION *);
};

typedef void (__fastcall *REGIONCALLBACK)(Tuple *, tagREGION *);

// A node in the list of blocks of a trace.
struct TRACEBLOCK {
    TRACEBLOCK *next;
    tagBLOCK *block;
};

struct tagTRACE {
    tagTRACE *next;                 // 0
    TRACEBLOCK *blocks;             // 4
    TRACEBLOCK **tail;              // 8
    int field_c;
    int field_10;
    int field_14;
    unsigned flags;                 // 18
};

struct tagBLOCK {
    tagBLOCK *next;                 // 0
    tagBLOCK *prev;                 // 4
    tagARC *outArcs;                // 8
    tagARC *inArcs;                 // c
    int field_10;
    int field_14;
    unsigned flags;                 // 18
    Tuple *first;                   // 1c
    Tuple *last;                    // 20
    tagTRACE *trace;                // 24
    int field_28;
    int field_2c;
    tagFUNC *func;                  // 30
    char pad_34[0x9c - 0x34];
    int number;                     // 9c
    char pad_a0[0xb8 - 0xa0];
    int weight;                     // b8
    char pad_bc[0xd0 - 0xbc];
    __int64 count;                  // d0  (how often the training run came here)
};

struct tagREGION {
    int field_0;
    int kind;                       // 4
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    int field_48;
    int field_4c;
    int field_50;
    int field_54;
    int field_58;
    Tuple *startTuple;              // 5c
    char pad_60[0xb8 - 0x60];
    int order;                      // b8
    char pad_bc[0xd0 - 0xbc];
    __int64 count;                  // d0  (how often the training run came here)
};

struct tagFUNC {
    tagSYMBOL *symbol;              // 0
    char pad_4[4];
    tagFLOWGRAPH *graph;            // 8
    char pad_c[0x30 - 0xc];
    REGIONNODE *regions;            // 30
    char pad_34[0x48 - 0x34];
    int lineBase;                   // 48
    char pad_4c[0xe4 - 0x4c];
    int flags;                      // e4
};

#pragma pack(push, 1)
struct SEGNAMEINFO {
    int field0;                     // 0
    char pad4[4];
    int field8;                     // 8
    char padc[2];
    char *name;                     // e
    char pad12[0x1a - 0x12];
    int field1a;                    // 1a
};
#pragma pack(pop)

#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    tagSYMBOL *nextSeg;             // 24
    char pad_28[0x37 - 0x28];
    char *name;                     // 37
};
#pragma pack(pop)

struct POGOSEGNODE {
    tagBLOCK *block;                // 0
    POGOSEGNODE *next;              // 4
    POGOSEGNODE *prev;              // 8
};

struct tagPOGOSEPCODE {
    tagSYMBOL *seg;                 // 0
    int field4;
    POGOSEGNODE *blocks;            // 8
    tagPOGOSEPCODE *next;           // c
};

struct tagARC {
    tagBLOCK *from;                 // 0
    tagBLOCK *to;                   // 4
    tagBLOCK *sink;                 // 8
    tagBLOCK *source;               // c
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0
    tagBLOCK *last;                 // 4
};

struct REGIONNODE {
    tagREGION *region;              // 0
    REGIONNODE *next;               // 4
};

// Profile data hanging off a tuple: taken and not-taken 64-bit execution counts.
struct PROFILECOUNTS {
    char pad[0x20];
    __int64 taken;                  // 20
    __int64 notTaken;               // 28
};

enum tagMEMPOOL { MEMPOOL_8 = 8 };

// Functions in c2.dll.
void __fastcall RgnWalkRegionBoundaries(tagFUNC *, REGIONCALLBACK, REGIONCALLBACK, int, int, int);
void __fastcall RgnPropagateRegionsThruFlowGraph(tagFUNC *);
tagREGION *__fastcall PogoOptTupleGetRegion(Tuple *);
void __fastcall PogoOptStartCatchRegion(Tuple *, tagREGION *);
void __fastcall PogoOptEndCatchRegion(Tuple *, tagREGION *);
void __fastcall PogoOptStartSEHRegion(Tuple *, tagREGION *);
void __fastcall PogoOptEndSEHRegion(Tuple *, tagREGION *);
int __fastcall PogoOptTraceIsDead(tagTRACE *);
void __fastcall PogoOptCombineTwoTraces(tagTRACE *, tagTRACE *);
void __fastcall PogoOptMoveBlock(tagBLOCK *, tagBLOCK *, tagFUNC *, int);
tagBLOCK *__fastcall PogoOptMergeForMetaBlock(tagFUNC *, tagBLOCK *, tagBLOCK *);
char *__fastcall getmem(unsigned, unsigned);
void __fastcall freemem(tagMEMPOOL);
int __fastcall PogoOptCanonBlock(tagFUNC *, tagBLOCK *, int);
int __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
char *__fastcall PogoOptExtractSegName(tagSYMBOL *, int);
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> PogoLogFilename;
struct MODULEOPTIONS { char pad_0[0x394]; unsigned char flags_394; };
extern __declspec(thread) MODULEOPTIONS *tls_850;
// The body from pogo/pogo.cpp, here so the linked build sees that it leaves edx alone.
__declspec(noinline) int __fastcall PogoCollectStatistics()
{
    if (!PogoLogFilename.value) {
        if (!(tls_850->flags_394 & 2))
            return 0;
    }
    return 1;
}
int __fastcall PogoPrint(int, const char *, ...);
__int64 __fastcall PogoOptTotalTaken(tagFUNC *, char *, __int64 &);
void __fastcall PogoOptPeeps(tagFUNC *);
void __fastcall PogoOptBuildRuns(tagFUNC *);
void __fastcall PogoOptBranchPairPeep(tagFUNC *);
void __fastcall PogoOptPrepTraceFormation(tagFUNC *);
void __fastcall PogoOptMergeSEHRegions(tagFUNC *);
void __fastcall PogoOptMergeCatchRegions(tagFUNC *);
int __fastcall PogoOptTraceIsDead(tagTRACE *);
void __fastcall PogoOptSplitTraces(tagTRACE *, tagTRACE **, tagTRACE **);
tagBLOCK *__fastcall PogoOptReorderTrace(tagBLOCK *, tagBLOCK *, tagTRACE *, tagFUNC *, int);
tagBLOCK *__fastcall PogoOptFormMetaBlock(tagFUNC *, tagTRACE *);
tagBLOCK *__fastcall PogoOptFormTracesAndMetaBlock(tagFUNC *, tagBLOCK *, tagBLOCK *, tagBLOCK **);
tagPOGOSEPCODE *__fastcall PogoOptAssignBlockToSegment(tagPOGOSEPCODE *, tagBLOCK *, tagSYMBOL *);
void __fastcall PogoOptRemoveCodesegInBB(tagBLOCK *);
void __fastcall PogoOptSeparateDeadCode(tagFUNC *, tagBLOCK *);
tagBLOCK *__fastcall PogoOptSeparateDeadTraces(tagFUNC *, tagTRACE **);
void __fastcall PogoOptRelocateSepCode(tagFUNC *, tagPOGOSEPCODE *);
tagTRACE *__fastcall PogoOptFormTraces(tagFUNC *, tagBLOCK **);
tagTRACE *__fastcall PogoOptFormTracesCoreImpact(tagTRACE *, tagBLOCK *, tagBLOCK *, tagBLOCK **, int);
tagBLOCK *__fastcall PogoOptFindBestPredecessorFull(tagBLOCK *, tagBLOCK *, int, unsigned);
tagBLOCK *__fastcall PogoOptFindBestSuccessorFull(tagBLOCK *, tagBLOCK *, int, unsigned);
void __fastcall PogoOptPeeps(tagFUNC *);
void __fastcall PogoOptInitSeparation(void);
int __fastcall PogoOptShouldSeparateDeadTrace(tagFUNC *, tagTRACE *, unsigned);
void __fastcall PogoOptRemoveCodesegInRegions(tagFUNC *, int);
void __fastcall PogoOptHandleCodesegInFuncEntrance(tagFUNC *);
void __fastcall PogoOptCanonFlowGraph(tagFUNC *);
void __fastcall PogoOptSeparateCodesegBlocks(tagFUNC *, tagBLOCK **, tagSYMBOL **, tagREGION **);
void __fastcall PogoOptRemoveCodesegAnnotation(tagFUNC *);
void __fastcall FgBuildFlowGraphMinimal(tagFUNC *, bool);
void __fastcall FgChangeSink(tagARC *, tagBLOCK *, tagFUNC *);
void __fastcall FgChangeSource(tagARC *, tagBLOCK *, tagFUNC *);
void __fastcall GrDeleteEdge(tagGRAPH *, tagGRAPHEDGE *);
tagBLOCK *__fastcall FgSplitBlock(tagFUNC *, tagBLOCK *, Tuple *);
void __fastcall FgDeleteBlock(tagFUNC *, tagBLOCK *);
void __fastcall FgFindDominatorsGraph(tagFLOWGRAPH *);
void __fastcall FgFreeDomInfoGraph(tagFLOWGRAPH *);
void __fastcall FgFreeExistingGraph(tagFUNC *);
void __fastcall FgCoalesceLabels(tagFUNC *);
void __fastcall FgOptimizeLabelBranch(tagFUNC *);
void __fastcall FgDeleteUnusedLabels(tagFUNC *);
tagSYMBOL *__fastcall extract_base_text_segm(tagSYMBOL *);
tagSYMBOL *__fastcall newlabel(void);
Tuple *__fastcall FgMakeLabelInBlock(tagSYMBOL *, tagBLOCK *);
void __fastcall FgMakeGoto(Tuple *, Tuple *);
void __fastcall set_region(Tuple *, tagREGION *);
tagSYMBOL *__fastcall build_septext_segm_comdat(tagSYMBOL *);
unsigned __fastcall newkey(void);
tagSYMBOL *__fastcall newseg(const char *, char *, unsigned, int, int);
void __fastcall seginit(tagSYMBOL *, tagSYMBOL *);
tagSYMBOL *__fastcall symadd(tagSYMBOL *, int);
void __fastcall Remove(Tuple *);
void __fastcall Unlink(tagBLOCK *);
void __fastcall Free(tagBLOCK *);

extern "C" __declspec(dllimport) int __cdecl strncpy_s(char *, unsigned, const char *, unsigned);
extern char *g_1003ca58;
extern char g_10016728;
extern void *g_1001d510;
extern void *g_1001d518;
extern void *g_1001d51c;
extern void *g_1001d514;
extern __declspec(thread) int tls_107c8;
extern __declspec(thread) int tls_1073c;
// The compiler's per-thread state. In this file's own link it starts at +0x100 of the thread's block.
struct ThreadState {
    char field_100[0xdccc - 0x100];
    tagFUNC *field_dccc;
    char field_dcd0[0x10760 - 0xdcd0];
    int field_10760;
};
extern __declspec(thread) ThreadState tls_100;
extern __declspec(thread) int tls_dc50;
extern __declspec(thread) int tls_107f4;
extern __declspec(thread) int tls_dc48;

struct SEGCHAIN {
    char pad0[4];
    void *p4;                       // 4
    char pad8[4];
    unsigned char kind;             // c
    char pad_d[0x18 - 0xd];
    void *p18;                      // 18
    char pad_1c[0x24 - 0x1c];
    void *p24;                      // 24
    char pad_28[0x30 - 0x28];
    void *p30;                      // 30
};

// The mask in a local, returned by value, keeps the full-width `and eax, 0x1e` of the original (docs/codegen.md).
static __forceinline int pogoLeafKindMask(unsigned kind)
{
    int mask = (1u << kind) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10213f60 exact
void __fastcall PogoOptCanonFlowGraph(tagFUNC *func)
{
    int changed = 0;
    for (tagBLOCK *b = func->graph->first->next; b; b = b->next) {
        if (!b->inArcs || b->next == func->graph->last)
            continue;
        if (!Tuple::FindNextLabelOrInstrBB(b->first))
            continue;
        changed |= PogoOptCanonBlock(func, b, 0);
    }
    if (changed)
        FgNumberBlocksHelper(func->graph, func->symbol, 1);
}

// @ 0x10213950 exact
Tuple *__fastcall PogoOptBlockFindCodesegTuple(tagBLOCK *b)
{
    Tuple *p = b->last->prev;
    int flagged = 0;
    Tuple *found = 0;
    while (p != b->first) {
        if (p->flags & 1)
            flagged = 1;
        else if (p->opcode == 0x5a0) {
            if (flagged)
                return p;
            if (!found)
                found = p;
        }
        p = p->prev;
    }
    return found;
}

// @ 0x10216200 exact
void __fastcall PogoOptStartSEHRegion(Tuple *t, tagREGION *region)
{
    if (!region->startTuple)
        region->startTuple = t;
}

// @ 0x102161e0 exact
void __fastcall PogoOptStartCatchRegion(Tuple *t, tagREGION *region)
{
    if (region->kind == 5 || region->kind == 6 || region->kind == 7 || region->kind == 8)
        region->startTuple = t;
}

// @ 0x10216370 exact
tagREGION *__fastcall PogoOptTupleGetRegion(Tuple *t)
{
    while (t && !t->block)
        t = Tuple::FindPrevLabelOrInstr(t);
    if (t)
        return (tagREGION *)t->block;
    return 0;
}

// @ 0x10213990 exact
tagREGION *__fastcall PogoOptBlockGetRegion(tagBLOCK *b)
{
    Tuple *t = Tuple::FindNextInstrBB(b->first);
    if (t)
        return PogoOptTupleGetRegion(t);
    tagREGION *r = 0;
    return r;
}

// @ 0x10214090 exact
void __fastcall PogoOptCombineTraces(tagTRACE *a, tagTRACE *b)
{
    for (; b; b = b->next)
        PogoOptCombineTwoTraces(a, b);
}

// @ 0x102140b0 exact
void __fastcall PogoOptCombineTwoTraces(tagTRACE *a, tagTRACE *b)
{
    for (TRACEBLOCK *n = b->blocks; n; n = n->next)
        n->block->trace = a;
    *a->tail = b->blocks;
    a->tail = b->tail;
}

// @ 0x10214dd0 exact
void __fastcall PogoOptMergeCatchRegions(tagFUNC *func)
{
    for (REGIONNODE *n = func->regions; n; n = n->next)
        n->region->startTuple = 0;
    RgnWalkRegionBoundaries(func, PogoOptStartCatchRegion, PogoOptEndCatchRegion, 0, 0, 0);
}

// Tuple::Remove never reads its second argument: with its body here the LTCG link leaves edx alone at the call.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    Tuple *prev = t->prev;
    prev->next = t->next;
    Tuple *next = t->next;
    next->prev = prev;
    Tuple::Free(t);
}

// @ 0x102157f0 exact
void __fastcall PogoOptRemoveCodesegInBB(tagBLOCK *b)
{
    Tuple *end = b->last;
    for (Tuple *t = b->first->next; t != end; ) {
        Tuple *next = t->next;
        if (t->opcode == 0x5a0)
            Tuple::Remove(t, 0);
        t = next;
    }
}

// @ 0x10214da0 exact
void __fastcall PogoOptLayoutTrace(tagTRACE **head, tagTRACE *t, tagTRACE ***tail)
{
    tagTRACE *p = *head;
    if (t == p)
        *head = p->next;
    else {
        while (p->next != t)
            p = p->next;
        p->next = t->next;
    }
    t->flags |= 2;
    tagTRACE **__restrict old = *tail;              // invented: the two stores may then change places, as in the original
    *old = t;
    *tail = (tagTRACE **)t;
}

// Stands in for PogoOptMoveBlock (0x10214ef0, 396 bytes; placeholder in pogoopt/rest.cpp): it links b in after a
// and, when flag is 0, looks at the branch that ended a (the original may invert it). Like the original it never
// reads func, so the whole-program link lets the caller push any value for it.
__declspec(noinline) void __fastcall PogoOptMoveBlock(tagBLOCK *a, tagBLOCK *b, tagFUNC *, int flag)
{
    if (a->next != b) {
        b->prev->next = b->next;
        b->next->prev = b->prev;
        b->next = a->next;
        b->prev = a;
        a->next->prev = b;
        a->next = b;
    }
    if (!flag && Tuple::HasBranchLabel(a->last))
        Tuple::InvertCBranch(a->last);
}

// @ 0x102158a0 exact
tagBLOCK *__fastcall PogoOptReorderTrace(tagBLOCK *b, tagTRACE *t, tagFUNC *func, int flag)
{
    // Each block goes after the one moved before it; only the first move gets the caller's flag.
    for (TRACEBLOCK *n = t->blocks; n; n = n->next) {
        tagBLOCK *block = n->block;
        PogoOptMoveBlock(b, block, func, flag);
        flag = 0;
        b = block;
    }
    return b;
}

// @ 0x102147f0 exact
tagBLOCK *__fastcall PogoOptFormMetaBlock(tagFUNC *func, tagTRACE *t)
{
    TRACEBLOCK *head = t->blocks;
    tagBLOCK *first = head->block;
    for (TRACEBLOCK *n = head->next; n; n = n->next)
        PogoOptMergeForMetaBlock(func, first, n->block);
    first->trace = 0;
    first->flags &= ~1u;
    return first;
}

// @ 0x102157b0 exact
void __fastcall PogoOptRemoveCodesegAnnotation(tagFUNC *func)
{
    tagFLOWGRAPH *g = func->graph;
    Tuple *end = g->last->last;
    for (Tuple *t = g->first->first->next; t != end; ) {
        Tuple *next = t->next;
        if (t->opcode == 0x5a0)
            Tuple::Remove(t, 0);
        t = next;
    }
}

// @ 0x10214eb0 exact
void __fastcall PogoOptMergeSEHRegions(tagFUNC *func)
{
    for (REGIONNODE *n = func->regions; n; n = n->next)
        n->region->startTuple = 0;
    RgnPropagateRegionsThruFlowGraph(func);
    RgnWalkRegionBoundaries(func, PogoOptStartSEHRegion, PogoOptEndSEHRegion, 0, 0, 0);
}

// @ 0x102161a0 forced 0,5,1,3,2,4,6
void __fastcall PogoOptSplitTraces(tagTRACE *t, tagTRACE **live, tagTRACE **dead)
{
    tagTRACE **dp = dead;
    tagTRACE **lp = live;
    while (t) {
        if (PogoOptTraceIsDead(t)) {
            *dp = t;
            dp = (tagTRACE **)t;
        } else {
            *lp = t;
            lp = (tagTRACE **)t;
        }
        t = t->next;
    }
    *lp = 0;
    *dp = 0;
}

// @ 0x10214280 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,19,18,20,21; shrinkwrap off
char *__fastcall PogoOptExtractSegName(tagSYMBOL *sym, int copy)
{
    if (!(sym->field_20 & 0x480) || !sym->name)
        return 0;
    SEGNAMEINFO *info = *(SEGNAMEINFO **)((char *)sym->name + 4);
    if (info->field0 != 1 || info->field1a != 1 || info->field8 != 6)
        return 0;
    char *s = info->name;
    if (!s)
        return 0;
    unsigned n = 0;
    if (!*s)
        return 0;
    while (s[n]) {
        char c = s[n];
        if (c < 'a' || c > 'z')
            if (c < 'A' || c > 'Z')
                if (c < '0' || c > '9')
                    if (c != '_')
                        return 0;
        ++n;
    }
    if (!n || n > 0x1e)
        return 0;
    if (!copy)
        return s;
    char *r = (char *)getmem(4, n + 1);
    strncpy_s(r, n + 1, s, n + 1);
    return r;
}

// @ 0x102138d0 exact
tagPOGOSEPCODE *__fastcall PogoOptAssignBlockToSegment(tagPOGOSEPCODE *list,
                                                       tagBLOCK *b, tagSYMBOL *seg)
{
    tagPOGOSEPCODE *prev = 0, *cur = list;
    while (cur && cur->seg != seg) {
        prev = cur;
        cur = cur->next;
    }
    if (!cur) {
        cur = (tagPOGOSEPCODE *)getmem(3, 0x10);
        cur->blocks = 0;
        cur->next = 0;
        cur->seg = seg;
        if (prev)
            prev->next = cur;
    }
    POGOSEGNODE *n = (POGOSEGNODE *)getmem(3, 0xc);
    n->prev = 0;
    n->block = b;
    n->next = cur->blocks;
    if (cur->blocks)
        cur->blocks->prev = n;
    cur->blocks = n;
    if (!list)
        list = cur;
    return list;
}

// @ 0x10216310 forced 0,2,3,4,5,6,7,8,1
int __fastcall PogoOptTraceIsDead(tagTRACE *t)
{
    TRACEBLOCK *n = t->blocks;
    if (n->block->count)
        return 0;
    // The other blocks are looked at only in these cases.
    if (tls_100.field_10760 || (tls_100.field_dccc->flags & 0x4a00000)) {
        while ((n = n->next) != 0) {
            if (n->block->count)
                return 0;
        }
    }
    return 1;
}

static __forceinline bool ExtendedBranch(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

static __forceinline int IsUnconditionalBranch(Tuple *t)
{
    return t->kind == 0x11 && !t->field_3c && t->opcode != 0x54d &&
           ((unsigned)t->opcode <= 0x5bb || ExtendedBranch(t->opcode));
}

// @ 0x10216210 forced speed off; prio _count$2 last
__int64 __fastcall PogoOptTotalTaken(tagFUNC *func, char *name, __int64 &before)
{
    if (!PogoCollectStatistics())
        return 0;
    __int64 taken = 0;
    __int64 bound = 0;          // the rarer way of each conditional branch
    for (Tuple *t = func->graph->first->first; t; t = t->next) {
        if (t->kind == 0x11 && !IsUnconditionalBranch(t)) {
            PROFILECOUNTS *p = (PROFILECOUNTS *)t->field_28;
            if (p) {
                __int64 count = p->taken;
                __int64 rarer = p->notTaken;
                if (count < rarer)
                    rarer = count;
                bound += rarer;
                taken += count;
            }
        }
    }
    if (!name)
        before = taken;
    else
        PogoPrint(0x81, "OPT:\t%s  Before: %I64d  After: %I64d  (lower bound %I64d)\n", name, before, taken, bound);
    return taken;
}
