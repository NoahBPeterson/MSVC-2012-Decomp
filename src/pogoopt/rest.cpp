// Profile-guided optimisation of the flow graph: the larger passes.
// The source here is a readable transcription of the disassembly; the ones that are not byte-exact are left open.
#include <string.h>

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    unsigned bits;
    int field_14;
    Tuple *prev;
    struct tagBLOCK *block;
    unsigned short line;
    unsigned short field_22;
    int field_24;
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;
    int field_3c;
};

struct tagBLOCK;
struct tagFUNC;
struct tagREGION;
struct tagSYMBOL;
struct tagTRACE;
struct tagFLOWGRAPH { tagBLOCK *first; tagBLOCK *last; };
struct tagFUNC {
    tagSYMBOL *symbol;
    char pad_4[4];
    tagFLOWGRAPH *graph;
    char pad_c[0x30 - 0xc];
    void *regions;
    char pad_34[0x48 - 0x34];
    int lineBase;
    char pad_4c[0xe4 - 0x4c];
    int flags;
};
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    void *outArcs;
    void *inArcs;
    char pad_10[0x1c - 0x10];
    Tuple *first;
    Tuple *last;
    char pad_24[0xb8 - 0x24];
    int weight;
    char pad_bc[0xd0 - 0xbc];
    int liveIn;
    int liveOut;
};
struct tagREGION {
    int field_0; int kind; char pad_8[0x5c - 8]; Tuple *startTuple;
};
struct tagARC { void *p0; tagARC *next; tagBLOCK *target; int field_c; };
struct TRACEBLOCK { TRACEBLOCK *next; tagBLOCK *block; };
struct tagTRACE {
    tagTRACE *next; TRACEBLOCK *blocks; TRACEBLOCK **tail;
    int field_c; int field_10; int field_14; unsigned flags;
};
struct tagSYMBOL { char pad[0x37]; char *name; };
struct POGOSEGNODE { void *p0; POGOSEGNODE *next; void *p8; };
struct tagPOGOSEPCODE { void *seg; int field4; POGOSEGNODE *blocks; tagPOGOSEPCODE *next; };

typedef void (__fastcall *REGIONCALLBACK)(Tuple *, tagREGION *);

void __fastcall RgnPropagateRegionsThruFlowGraph(tagFUNC *);
void __fastcall RgnWalkRegionBoundaries(tagFUNC *, REGIONCALLBACK, REGIONCALLBACK, int, int, int);
tagREGION *__fastcall PogoOptTupleGetRegion(Tuple *);
Tuple *__fastcall PogoOptBlockFindCodesegTuple(tagBLOCK *);
tagBLOCK *__fastcall PogoOptMergeForMetaBlock(tagFUNC *, tagBLOCK *, tagBLOCK *);
tagBLOCK *__fastcall PogoOptFormMetaBlock(tagFUNC *, tagTRACE *);
tagBLOCK *__fastcall PogoOptFormTracesAndMetaBlock(tagFUNC *, tagBLOCK *, tagBLOCK *, tagBLOCK **);
tagTRACE *__fastcall PogoOptFormTraces(tagFUNC *);
tagTRACE *__fastcall PogoOptFormTracesCoreImpact(tagTRACE *, tagBLOCK *, tagBLOCK *, tagBLOCK **, int);
void __fastcall PogoOptSplitTraces(tagTRACE *, tagTRACE **, tagTRACE **);
void __fastcall PogoOptCombineTraces(tagTRACE *, tagTRACE *);
tagBLOCK *__fastcall PogoOptReorderTrace(tagBLOCK *, tagTRACE *, tagFUNC *, int);
tagBLOCK *__fastcall PogoOptSeparateDeadTraces(tagFUNC *, tagTRACE **);
void __fastcall PogoOptSeparateDeadCode(tagFUNC *, tagBLOCK *);
void __fastcall PogoOptMergeSEHRegions(tagFUNC *);
void __fastcall PogoOptMergeCatchRegions(tagFUNC *);
void __fastcall PogoOptRemoveCodesegInBB(tagBLOCK *);
void __fastcall PogoOptHandleCodesegInFuncEntrance(tagFUNC *);
void __fastcall PogoOptCanonFlowGraph(tagFUNC *);
int __fastcall PogoOptCanonBlock(tagFUNC *, tagBLOCK *, int);
void __fastcall PogoOptAssignBlockToSegment(tagPOGOSEPCODE *, tagBLOCK *, tagSYMBOL *);
int __fastcall PogoOptShouldSeparateDeadTrace(tagFUNC *, tagTRACE *, unsigned);
void __fastcall PogoOptCodeMotion(tagFUNC *);
void __fastcall PogoOptMoveBlock(tagBLOCK *, tagBLOCK *, tagFUNC *, int);
void __fastcall FgFreeDomInfoGraph(tagFLOWGRAPH *);
void __fastcall FgFreeExistingGraph(tagFUNC *);
void __fastcall FgCoalesceLabels(tagFUNC *);
void __fastcall FgOptimizeLabelBranch(tagFUNC *);
void __fastcall FgDeleteUnusedLabels(tagFUNC *);
void __fastcall FgBuildFlowGraphMinimal(tagFUNC *, bool);
void __fastcall FgChangeSink(tagARC *, tagBLOCK *, tagFUNC *);
void __fastcall FgChangeSource(tagARC *, tagBLOCK *, tagFUNC *);
void __fastcall GrDeleteEdge(tagFLOWGRAPH *, tagARC *);
void __fastcall FgSplitBlock(tagFUNC *, tagBLOCK *, Tuple *);
void __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
tagSYMBOL *__fastcall extract_base_text_segm(tagSYMBOL *);
tagSYMBOL *__fastcall build_septext_segm_comdat(tagSYMBOL *);
int __fastcall PogoOptExtractSegName(tagSYMBOL *, int);
Tuple *__fastcall FindPrevInstr(Tuple *);
Tuple *__fastcall FindNextInstr(Tuple *);
Tuple *__fastcall FindNextInstrBB(Tuple *);
Tuple *__fastcall FindNextOpcodeBB(Tuple *, unsigned);
Tuple *__fastcall FindOrMakeAnAdjacentLabel(tagBLOCK *);
Tuple *__fastcall MakePragma(unsigned);
void __fastcall FgMakeGoto(Tuple *, Tuple *);
void __fastcall InsertAfter(Tuple *, Tuple *);
int __fastcall HasFallThrough(Tuple *);
void __fastcall Remove(Tuple *, int);
void __fastcall Unlink(Tuple *);
void __fastcall Free(Tuple *);
extern void *g_1001d510;
extern void *g_1001d518;
typedef tagTRACE *(__fastcall *TRACECALL4)(tagTRACE *, tagBLOCK *, tagTRACE *, tagBLOCK **);
extern __declspec(thread) int tls_10734;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_10860;
extern __declspec(thread) int tls_10864;
extern __declspec(thread) tagFUNC *tls_dccc;
extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_dcb0;
extern __declspec(thread) int tls_107fc;

// @ 0x10215820 open other: the original branches through several cold skip targets; register allocation differs
void __fastcall PogoOptRemoveCodesegInRegions(tagFUNC *func, int flag)
{
    RgnPropagateRegionsThruFlowGraph(func);
    Tuple *end = func->graph->last->last;
    for (Tuple *p = func->graph->first->first->next; p != end; ) {
        Tuple *next = p->next;
        if (p->opcode == 0x5a0) {
            tagREGION *r = PogoOptTupleGetRegion(p);
            int remove = 0;
            if (!flag)
                remove = 1;
            else if (r->kind != 5 && r->kind != 6 && r->kind != 7 && r->kind != 8) {
                void *q = *(void **)((char *)r + 0x10);
                if (q && *(int *)((char *)q + 4) != 2)
                    remove = 1;
            }
            if (remove)
                Remove(p, 0);
        }
        p = next;
    }
}

// @ 0x102140e0 open other: the original compares the two predecessor blocks through Tuple.prev->field_28; register allocation differs
void __fastcall PogoOptEndCatchRegion(Tuple *t, tagREGION *region)
{
    if (region->kind != 5 && region->kind != 6 && region->kind != 7 && region->kind != 8)
        return;
    void *a = *(void **)((char *)region->startTuple->prev + 0x28);
    void *b = *(void **)((char *)t->prev + 0x28);
    if (a == b)
        return;
    void *arg = *(void **)((char *)b + 4);
    if (a == arg)
        return;
    char *mem = (char *)0;
    PogoOptFormTracesAndMetaBlock(tls_dccc, (tagBLOCK *)a, (tagBLOCK *)arg, (tagBLOCK **)&mem);
    ((tagBLOCK *)a)->liveOut = 0;
    ((tagBLOCK *)a)->liveIn = 1;
    region->startTuple = 0;
}

// @ 0x10214170 open other: the original uses several temporaries for the two region boundaries; register allocation differs
void __fastcall PogoOptEndSEHRegion(Tuple *t, tagREGION *region)
{
    if (region->kind == 2)
        return;
    char *mem = (char *)0;
    void *a = *(void **)((char *)region->startTuple->prev + 0x28);
    void *b = *(void **)((char *)t->prev + 0x28);
    if (a != b && a != *(void **)((char *)b + 4)) {
        PogoOptFormTracesAndMetaBlock(tls_dccc, (tagBLOCK *)a, (tagBLOCK *)*(void **)((char *)b + 4), (tagBLOCK **)&mem);
    }
    if (region->kind != 3) {
        void *q = *(void **)((char *)region + 0x10);
        void *sb = *(void **)((char *)*(void **)((char *)q + 0x5c) + 0x18);
        void *blk = *(void **)((char *)sb + 0x28);
        PogoOptMoveBlock((tagBLOCK *)blk, (tagBLOCK *)blk, tls_dccc, 1);
        PogoOptFormTracesAndMetaBlock(tls_dccc, (tagBLOCK *)blk, (tagBLOCK *)blk, (tagBLOCK **)&mem);
    }
}

// @ 0x10214e00 open other: the original deletes arcs in two loops and uses [ebp+8] as the arc cursor; register allocation differs
tagBLOCK *__fastcall PogoOptMergeForMetaBlock(tagFUNC *func, tagBLOCK *a, tagBLOCK *b)
{
    tagARC *arc = (tagARC *)a->outArcs;
    while (arc) {
        tagARC *next = arc->next;
        if (arc->target == b)
            GrDeleteEdge(func->graph, arc);
        else
            FgChangeSink(arc, b, func);
        arc = next;
    }
    arc = (tagARC *)a->inArcs;
    while (arc) {
        tagARC *next = arc->next;
        if (arc->target == b)
            GrDeleteEdge(func->graph, arc);
        else
            FgChangeSource(arc, b, func);
        arc = next;
    }
    b->last = a->last;
    Unlink(a->first);
    Free(a->first);
    if (a->prev) a->prev->next = a->next;
    if (a->next) a->next->prev = a->prev;
    return b;
}

// @ 0x102148a0 open other: the original calls the trace formation routine through g_1001d510/g_1001d518; control flow differs
tagBLOCK *__fastcall PogoOptFormTracesAndMetaBlock(tagFUNC *func, tagBLOCK *b1, tagBLOCK *b2, tagBLOCK **out)
{
    if (b1 == b2)
        return b1;
    if (b1->prev == b2)
        return b1;
    tagTRACE *tr = ((tagTRACE *(__fastcall *)(tagTRACE *, tagBLOCK *, tagBLOCK *, tagBLOCK **, int))g_1001d510)(
        0, b2->prev, b1->prev, out, 1);
    if (!tr)
        return b1;
    tagTRACE *live = 0, *dead = 0;
    PogoOptSplitTraces(tr, &live, &dead);
    tagTRACE *other = ((TRACECALL4)g_1001d518)(0, b1->prev, 0, out);
    tagTRACE *t = other ? other : live;
    if (t) {
        PogoOptCombineTraces(t, t->next);
        t->next = 0;
    }
    PogoOptReorderTrace(b1, t, func, 0);
    tagBLOCK *m = PogoOptFormMetaBlock(func, t);
    PogoOptMergeForMetaBlock(func, b1, m);
    PogoOptMergeForMetaBlock(func, b2, m);
    return b1;
}

// @ 0x10216390 open other: the original sorts on liveOut then liveIn then weight; the build's comparison tree differs
void __fastcall PogoQuickSortBlocks(tagBLOCK **blocks, long lo, long hi)
{
    tagBLOCK **save = blocks;
    if (lo < 0 || lo >= hi)
        return;
    long mid = (lo + hi) / 2;
    tagBLOCK *t = blocks[lo]; blocks[lo] = blocks[mid]; blocks[mid] = t;
    long i = lo, j = lo + 1;
    while (j <= hi) {
        tagBLOCK *a = blocks[j], *b = blocks[lo];
        int cmp = 0;
        if (a->liveOut != b->liveOut) cmp = a->liveOut > b->liveOut ? 1 : -1;
        else if (a->liveIn != b->liveIn) cmp = a->liveIn > b->liveIn ? 1 : -1;
        else if (a->weight < b->weight) cmp = 1;
        if (cmp > 0) {
            blocks[i++] = a;
        }
        ++j;
    }
    t = blocks[lo]; blocks[lo] = blocks[i - 1]; blocks[i - 1] = t;
    PogoQuickSortBlocks(save, lo, i - 2);
    PogoQuickSortBlocks(save, i, hi);
}

// @ 0x10215c00 open other: the original makes a separate code segment with a pragma 0x59f; register allocation differs
void __fastcall PogoOptSeparateDeadCode(tagFUNC *func, tagBLOCK *b)
{
    if (!tls_10860 && !tls_10864)
        return;
    if (!b)
        return;
    tagBLOCK *owner = b->prev;
    Tuple *t = FindPrevInstr(owner->last);
    if (t->flags & 1 && HasFallThrough(t)) {
        Tuple *next = FindNextInstr(owner->last);
        if (next->kind == 0x11 && !next->field_3c &&
            next->opcode != 0x54d && next->opcode > 0x5bb && next->opcode < 0x71d &&
            next->opcode != 0x627 && next->opcode != 0x63f && next->opcode != 0x6ae && next->opcode != 0x6af) {
            owner = owner->next;
        }
    }
    tls_dcbc = *(unsigned short *)((char *)owner->last + 0x20);
    if (*(unsigned short *)((char *)owner->last + 0x20))
        tls_dcb0 = *(unsigned short *)((char *)owner->last + 0x20) + func->lineBase;
    Tuple *label = FindOrMakeAnAdjacentLabel(owner);
    FgMakeGoto(label, owner->last);
    ++tls_107fc;
    Tuple *pragma = MakePragma(0x59f);
    pragma->field_28 = (int)build_septext_segm_comdat(func->symbol);
    InsertAfter(owner->last, pragma);
}

// @ 0x10214af0 open other: the original mixes strncmp with block splitting; register allocation differs
void __fastcall PogoOptHandleCodesegInFuncEntrance(tagFUNC *func)
{
    int split = 0;
    tagBLOCK *b = func->graph->first;
    while (b) {
        Tuple *t = PogoOptBlockFindCodesegTuple(b);
        char *seg = t ? (char *)PogoOptExtractSegName((tagSYMBOL *)t->field_28, 0) : 0;
        if (t && seg) {
            tagSYMBOL *base = extract_base_text_segm(func->symbol);
            if (strncmp((const char *)base->name, seg, strlen((const char *)base->name)) != 0) {
                Tuple *n = FindNextOpcodeBB(b->first, 0x595);
                if (n) {
                    FgSplitBlock(func, b, n->next);
                    PogoOptCanonBlock(func, b, 1);
                }
            }
        }
        PogoOptRemoveCodesegInBB(b);
        if (!split && FindNextInstrBB(b->first))
            split = 1;
        b = b->next;
    }
    if (split)
        FgBuildFlowGraphMinimal(func, false);
    if (tls_1073c != 2)
        FgNumberBlocksHelper(func->graph, func->symbol, 1);
}

// @ 0x10213cb0 open other: the original keeps several trace lists on the stack; register allocation differs
tagTRACE *__fastcall PogoOptBuildRuns(tagFUNC *func)
{
    tagTRACE *traces = PogoOptFormTraces(func);
    if (tls_10734 && traces) {
        tagTRACE *live = 0, *dead = 0;
        PogoOptSplitTraces(traces, &live, &dead);
        tagBLOCK *first = func->graph->first;
        tagTRACE *r = ((TRACECALL4)g_1001d518)(0, first, live, 0);
        for (tagTRACE *t = r; t; t = t->next)
            PogoOptReorderTrace(first, t, func, t == r);
        if (dead)
            PogoOptSeparateDeadTraces(func, &dead);
        PogoOptSeparateDeadCode(func, first);
    }
    FgFreeDomInfoGraph(func->graph);
    FgFreeExistingGraph(func);
    FgCoalesceLabels(func);
    FgOptimizeLabelBranch(func);
    FgDeleteUnusedLabels(func);
    return traces;
}

// @ 0x10215ab0 open other: the original walks three parallel arrays of blocks, symbols and regions; register allocation differs
void __fastcall PogoOptSeparateCodesegBlocks(tagFUNC *func, tagBLOCK **blocks, tagSYMBOL **segs, tagREGION **regions)
{
    PogoOptAssignBlockToSegment(0, 0, 0);
    PogoOptHandleCodesegInFuncEntrance(func);
    PogoOptRemoveCodesegInRegions(func, 0);
    PogoOptCanonFlowGraph(func);
}

// @ 0x10215630 open other: the original relocates each separated block through FgSplitBlock; register allocation differs
void __fastcall PogoOptRelocateSepCode(tagFUNC *func, tagPOGOSEPCODE *sep)
{
    for (; sep; sep = sep->next) {
        for (POGOSEGNODE *n = sep->blocks; n; n = n->next) {
            FgSplitBlock(func, (tagBLOCK *)n->p0, ((tagBLOCK *)n->p0)->first);
        }
    }
}

// @ 0x10214ef0 open other: the original reorders four block lists with a different register allocation
void __fastcall PogoOptMoveBlock(tagBLOCK *a, tagBLOCK *b, tagFUNC *func, int flag)
{
    if (a == b)
        return;
    a->prev->next = a->next;
    a->next->prev = a->prev;
    a->prev = b->prev;
    a->next = b;
    b->prev->next = a;
    b->prev = a;
}

// @ 0x10213730 open other: the original applies directed code motion through a byte-coded annotation; control flow differs
void __fastcall PogoOptAnnotationDirectedCodeMotion(tagFUNC *func)
{
    PogoOptCodeMotion(func);
}

// @ 0x10213dc0 open other: the original walks predecessors and splices labels; register allocation differs
int __fastcall PogoOptCanonBlock(tagFUNC *func, tagBLOCK *b, int flag)
{
    int changed = 0;
    Tuple *t = FindNextInstrBB(b->first);
    if (t && t->opcode == 0x54d) {
        Remove(t, 0);
        changed = 1;
    }
    return changed;
}

// @ 0x10214950 open other: the original builds traces over a range of blocks; register allocation differs
tagTRACE *__fastcall PogoOptFormTracesCoreImpact(tagTRACE *head, tagBLOCK *first, tagBLOCK *last, tagBLOCK **blocks, int flag)
{
    if (first == last)
        return head;
    return ((tagTRACE *(__fastcall *)(tagTRACE *, tagBLOCK *, tagBLOCK *, tagBLOCK **, int))g_1001d510)(
        head, first, last, blocks, flag);
}
