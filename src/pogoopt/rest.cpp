// Profile-guided optimisation of the flow graph: the larger passes.
// The source here is a readable transcription of the disassembly; the ones that are not byte-exact are left open.
#include <string.h>
#include "accessors.h"

CHECKED_READ(liveOut)
CHECKED_READ(line)

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    unsigned bits;
    int field_14;
    Tuple *prev;
    struct tagREGION *region;
    unsigned short line;
    unsigned short field_22;
    int field_24;
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    static void Remove(Tuple *, int);
    static Tuple *FindPrevInstr(Tuple *);
    static Tuple *FindNextInstr(Tuple *);
    static Tuple *FindNextInstrBB(Tuple *);
    static Tuple *FindNextOpcodeBB(Tuple *, unsigned long);
    static Tuple *FindOrMakeAnAdjacentLabel(Tuple *);
    static Tuple *MakePragma(unsigned long);
    static void InsertAfter(Tuple *, Tuple *);
    static int HasFallThrough(Tuple *);
    static int HasBranchLabel(Tuple *);
    static void MoveAfter(Tuple *, Tuple *);
    static Tuple *FindPrevLabelOrInstr(Tuple *);
    static Tuple *FindPrevLabelOrInstrBB(Tuple *);
    void set_region(struct tagREGION *);
    static void Unlink(Tuple *);
    static void Free(Tuple *);
};
// The block that a region's start or end tuple stands for: its label tuple's block.
static __forceinline struct tagBLOCK *LabelBlock(Tuple *t) { return (struct tagBLOCK *)t->prev->field_28; }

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
    struct tagARC *preds;
    struct tagARC *succs;
    char pad_10[0x18 - 0x10];
    unsigned flags;                 // bit 0: already in a trace
    Tuple *first;
    Tuple *last;
    struct tagTRACE *trace;
    char pad_28[0x9c - 0x28];
    struct tagBV *dominators;
    char pad_a0[0xb8 - 0xa0];
    unsigned number;
    char pad_bc[0xd0 - 0xbc];
    int liveIn;
    int liveOut;
};
struct tagREGION {
    int field_0; int kind; int field_8; int field_c; tagREGION *parent; char pad_14[0x5c - 0x14]; Tuple *startTuple;
};
struct tagARC { tagARC *nextSucc; tagARC *nextPred; tagBLOCK *source; tagBLOCK *dest; };
struct TRACEBLOCK { TRACEBLOCK *next; tagBLOCK *block; };
struct tagTRACE {
    tagTRACE *next; TRACEBLOCK *blocks; TRACEBLOCK *last;
    int field_c; int field_10; int field_14; unsigned live : 1; unsigned flags : 31; int field_1c;
};
struct tagSYMBOL { char pad_0[4]; char *name; char pad_8[0xc - 8]; tagSYMBOL *segment; };
struct POGOSEGNODE { tagBLOCK *block; POGOSEGNODE *next; POGOSEGNODE *prev; };
struct tagPOGOSEPCODE { tagSYMBOL *seg; int field4; POGOSEGNODE *blocks; tagPOGOSEPCODE *next; };

typedef void (__fastcall *REGIONCALLBACK)(Tuple *, tagREGION *);

// An unconditional branch.
static __forceinline bool IsGoto(Tuple *t)
{
    return t->kind == 0x11 && !t->field_3c && t->opcode != 0x54d &&
           (t->opcode <= 0x5bb || t->opcode >= 0x71d || t->opcode == 0x627 || t->opcode == 0x63f ||
            t->opcode == 0x6ae || t->opcode == 0x6af);
}

void __fastcall RgnPropagateRegionsThruFlowGraph(tagFUNC *);
void __fastcall RgnWalkRegionBoundaries(tagFUNC *, REGIONCALLBACK, REGIONCALLBACK, int, int, int);
tagREGION *__fastcall PogoOptTupleGetRegion(Tuple *);
Tuple *__fastcall PogoOptBlockFindCodesegTuple(tagBLOCK *);
tagBLOCK *__fastcall PogoOptMergeForMetaBlock(tagFUNC *, tagBLOCK *, tagBLOCK *);
tagBLOCK *__fastcall PogoOptFormMetaBlock(tagFUNC *, tagTRACE *);
tagBLOCK *__fastcall PogoOptFormTracesAndMetaBlock(tagFUNC *, tagBLOCK *, tagBLOCK *, tagBLOCK **);
tagTRACE *__fastcall PogoOptFormTraces(tagFUNC *, tagBLOCK **);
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
tagPOGOSEPCODE *__fastcall PogoOptAssignBlockToSegment(tagPOGOSEPCODE *, tagBLOCK *, tagSYMBOL *);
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
int __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
tagSYMBOL *__fastcall extract_base_text_segm(tagSYMBOL *);
tagSYMBOL *__fastcall build_septext_segm_comdat(tagSYMBOL *);
char *__fastcall PogoOptExtractSegName(tagSYMBOL *, int);
Tuple *__fastcall FgMakeGoto(Tuple *, Tuple *);
char *__fastcall getmem(unsigned pool, unsigned size);
tagREGION *__fastcall PogoOptBlockGetRegion(tagBLOCK *);
void __fastcall PogoOptRemoveCodesegAnnotation(tagFUNC *);
void __fastcall PogoOptRelocateSepCode(tagFUNC *, tagPOGOSEPCODE *);
void __fastcall PogoOptSeparateCodesegBlocks(tagFUNC *, tagBLOCK **, tagSYMBOL **, tagREGION **);
void __fastcall PogoQuickSortBlocks(tagBLOCK **, long, long);
void __fastcall FgFindDominatorsGraph(tagFLOWGRAPH *);
Tuple *__fastcall FgMakeLabelInBlock(tagSYMBOL *, tagBLOCK *);
void __fastcall FgDeleteBlock(tagFUNC *, tagBLOCK *);
tagSYMBOL *__fastcall newlabel();
unsigned long __fastcall newkey();
tagSYMBOL *__fastcall newseg(const char *name, char *attributes, unsigned long key, int, int);
tagSYMBOL *__fastcall seginit(tagSYMBOL *);
tagSYMBOL *__fastcall symadd(tagSYMBOL *, int);
int __fastcall RgnIs1ContainedBy2(tagREGION *, tagREGION *);
struct tagFBVNEXTPOS { int field_0[5]; };
unsigned long __fastcall FbvNextEx(tagBV *, tagFBVNEXTPOS *);
char __fastcall FbvTestBit(tagBV *, unsigned long);
extern char g_10016728[];                                 // the attributes of a separated code segment
typedef tagBLOCK *(__fastcall *NEXTINTRACE)(tagBLOCK *, tagBLOCK *first, tagBLOCK *last, int);
extern NEXTINTRACE g_1001d514;                            // the block to put before a trace
extern NEXTINTRACE g_1001d51c;                            // the block to put after a trace
extern void *g_1001d510;
extern void *g_1001d518;
typedef tagTRACE *(__fastcall *TRACEORDER)(tagFUNC *, tagTRACE *, tagBLOCK *);
struct PogoOptState { char pad_0[0xdc48]; unsigned blockCount; char pad_dc4c[0x10734 - 0xdc4c]; int field_10734; char pad_10738[0x107f4 - 0x10738]; int separated; };
extern __declspec(thread) PogoOptState tls_8;              // the thread's state from offset 8 on
typedef tagTRACE *(__fastcall *TRACECALL4)(tagTRACE *, tagBLOCK *, tagTRACE *, tagBLOCK **);
extern __declspec(thread) int tls_10734;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_10860;
extern __declspec(thread) int tls_10864;
extern __declspec(thread) tagFUNC *tls_dccc;
extern __declspec(thread) unsigned tls_dc50;             // blocks in the flow graph
extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_dcb0;
extern __declspec(thread) int tls_107fc;
extern __declspec(thread) int tls_1077c;                // some function has a code segment annotation

// @ 0x10215820 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1
void __fastcall PogoOptRemoveCodesegInRegions(tagFUNC *func, int flag)
{
    RgnPropagateRegionsThruFlowGraph(func);
    Tuple *end = func->graph->last->last;
    for (Tuple *p = func->graph->first->first->next; p != end; ) {
        Tuple *next = p->next;
        if (p->opcode == 0x5a0) {
            tagREGION *r = PogoOptTupleGetRegion(p);
            if (flag) {
                do {
                    if (r->kind == 5 || r->kind == 6 || r->kind == 7 || r->kind == 8) {
                        Tuple::Remove(p, 0);
                        break;
                    }
                    r = *(tagREGION **)((char *)r + 0x10);
                } while (r);
            } else {
                if (r->kind != 2)
                    Tuple::Remove(p, 0);
            }
        }
        p = next;
    }
}

// @ 0x102140e0 exact
void __fastcall PogoOptEndCatchRegion(Tuple *t, tagREGION *region)
{
    if (region->kind != 5 && region->kind != 6 && region->kind != 7 && region->kind != 8)
        return;
    tagBLOCK *start = LabelBlock(region->startTuple);
    tagBLOCK *end = LabelBlock(t);
    if (end != start) {
        end = end->prev;
        if (start != end)
            PogoOptFormTracesAndMetaBlock(tls_dccc, start, end, (tagBLOCK **)getmem(8, tls_dc50 * sizeof(tagBLOCK *)));
    }
    start->liveOut = 0;
    start->liveIn = 1;
    region->startTuple = 0;
}

// @ 0x10214170 forced conv ?PogoOptMoveBlock@@YIXPAUtagBLOCK@@0PAUtagFUNC@@H@Z dead=2
void __fastcall PogoOptEndSEHRegion(Tuple *t, tagREGION *region)
{
    if (region->kind == 2)
        return;
    tagBLOCK **blocks = (tagBLOCK **)getmem(8, tls_dc50 * sizeof(tagBLOCK *));
    tagBLOCK *start = LabelBlock(region->startTuple);
    tagBLOCK *end = LabelBlock(t);
    if (end != start && start != end->prev)
        PogoOptFormTracesAndMetaBlock(tls_dccc, start, end->prev, blocks);
    if (region->kind != 3) {
        tagBLOCK *outer = LabelBlock(region->parent->startTuple);
        PogoOptMoveBlock(outer, start, tls_dccc, 1);
        PogoOptFormTracesAndMetaBlock(tls_dccc, outer, start, blocks);
    }
}

tagBLOCK *__fastcall PogoOptMergeForMetaBlock(tagFUNC *func, tagBLOCK *a, tagBLOCK *b);

tagBLOCK *__fastcall PogoOptFormTracesAndMetaBlock(tagFUNC *func, tagBLOCK *b1, tagBLOCK *b2, tagBLOCK **out);

void __fastcall PogoQuickSortBlocks(tagBLOCK **blocks, long lo, long hi);

// @ 0x10215c00 exact
void __fastcall PogoOptSeparateDeadCode(tagFUNC *func, tagBLOCK *b)
{
    if (!(tls_10864 | tls_10860) || !b)
        return;
    tagBLOCK *last = b->prev;
    Tuple *t = Tuple::FindPrevInstr(last->last);
    if (!(t->flags & 1) || Tuple::HasFallThrough(t)) {
        Tuple *next = Tuple::FindNextInstr(last->last);
        if (next->kind == 0x11 && !next->field_3c && next->opcode != 0x54d &&
            (next->opcode <= 0x5bb || next->opcode >= 0x71d || next->opcode == 0x627 || next->opcode == 0x63f ||
             next->opcode == 0x6ae || next->opcode == 0x6af)) {
            last = last->next;
        } else {
            tls_dcbc = next->line;
            if (next->line)
                tls_dcb0 = next->line + func->lineBase;
            Tuple *label = Tuple::FindOrMakeAnAdjacentLabel(last->last);
            FgMakeGoto(label, last->last);
        }
    }
    ++tls_107fc;
    Tuple *pragma = Tuple::MakePragma(0x59f);
    pragma->field_28 = (int)build_septext_segm_comdat(func->symbol);
    Tuple::InsertAfter(last->last, pragma);
}

void __fastcall PogoOptHandleCodesegInFuncEntrance(tagFUNC *func);

// @ 0x10215ab0 open 94% regalloc: with LTCG knowledge that FindNextInstrBB leaves edx alone, useDominators sits in edx and list in ebx (needs a // build: ltcg file with that callee's body; this file has no such line). Then closest still is not held in esi (segs takes it; reg closest esi is refused, prio does not give it) and the list / func slots are swapped
void __fastcall PogoOptSeparateCodesegBlocks(tagFUNC *func, tagBLOCK **blocks, tagSYMBOL **segs, tagREGION **regions)
{
    int useDominators = 1;
    // Never read, but the original stores it: 1 here, 0 after a block got its segment.
    int first = 1;
    tagPOGOSEPCODE *list = 0;
    // Two tests, which c2 joins into one; a single mask test makes useDominators branchless.
    if ((func->flags & 0x4000000) || (func->flags & 0xa00000))
        useDominators = 0;
    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        if (b == func->graph->last || !Tuple::FindNextInstrBB(b->first))
            continue;
        tagSYMBOL *seg = segs[b->number];
        if (!seg) {
            // No annotation of its own: the segment of the closest dominator that has one.
            if (!useDominators)
                continue;
            tagREGION *region = regions[b->number];
            tagFBVNEXTPOS pos;
            unsigned long closest;
            for (unsigned long i = FbvNextEx(b->dominators, &pos); i != -1UL; i = FbvNextEx(0, &pos)) {
                if (!segs[i])
                    continue;
                if (region && regions[i] && !RgnIs1ContainedBy2(region, regions[i]))
                    continue;
                if (!seg) {
                    seg = segs[i];
                    closest = i;
                } else if (FbvTestBit(blocks[i]->dominators, blocks[closest]->number)) {
                    seg = segs[i];
                    closest = i;
                }
            }
        }
        if (seg) {
            list = PogoOptAssignBlockToSegment(list, b, seg);
            if (first)
                first = 0;
        }
    }
    PogoOptRelocateSepCode(func, list);
}

// @ 0x10213730 forced 0,1,2,3,4,6,5,7,8,9,10,11,13,14,12,15,16,17,18,19,20,21,22,23,24,25,26,27,28; conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1; prio _segs$1 first; reg _segs$1 ebx; reg t338 ecx; slot _firstSeg$1$4131 -8; slot _found$1$4132 -4
void __fastcall PogoOptAnnotationDirectedCodeMotion(tagFUNC *func)
{
    if (!tls_1077c)
        return;
    // Move each code segment pragma behind the labels that follow it.
    for (Tuple *t = func->graph->first->first; t; t = t->next) {
        if (t->kind == 0x16 && t->opcode == 0x59e) {
            while (t->next->kind == 0x1a)
                Tuple::MoveAfter(t->next, t);
        }
    }
    FgBuildFlowGraphMinimal(func, false);
    if (tls_1073c != 2)
        FgNumberBlocksHelper(func->graph, func->symbol, 1);
    if (func->flags & 0xa00000)
        PogoOptRemoveCodesegInRegions(func, 1);
    else if (func->flags & 0x4000000)
        PogoOptRemoveCodesegInRegions(func, 0);
    PogoOptHandleCodesegInFuncEntrance(func);
    PogoOptCanonFlowGraph(func);
    FgFindDominatorsGraph(func->graph);

    tagBLOCK **blocks = (tagBLOCK **)getmem(8, tls_dc50 * sizeof(tagBLOCK *));
    tagSYMBOL **segs = (tagSYMBOL **)getmem(8, tls_dc50 * sizeof(tagSYMBOL *));
    tagREGION **regions = (tagREGION **)getmem(8, tls_dc50 * sizeof(tagREGION *));
    tagSYMBOL *firstSeg = 0;
    int found = 0;
    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        blocks[b->number] = b;
        regions[b->number] = PogoOptBlockGetRegion(b);
        Tuple *t = PogoOptBlockFindCodesegTuple(b);
        if (t) {
            tagSYMBOL *seg = (tagSYMBOL *)t->field_28;
            if (!firstSeg)
                firstSeg = seg;
            if (firstSeg == seg || !(func->flags & 0x4a00000)) {
                segs[b->number] = seg;
                found = 1;
                continue;
            }
        }
        segs[b->number] = 0;
    }
    if (found)
        PogoOptSeparateCodesegBlocks(func, blocks, segs, regions);
    FgFreeExistingGraph(func);
    PogoOptRemoveCodesegAnnotation(func);
}

// @ 0x10213dc0 exact
int __fastcall PogoOptCanonBlock(tagFUNC *func, tagBLOCK *b, int flag)
{
    tagBLOCK *next = b->next;
    Tuple *last = b->last->prev;
    if (!flag && (last->flags & 1) && !Tuple::HasFallThrough(last))
        return 0;
    Tuple *t = next->first->next;
    if (t->kind != 0x1a) {
        if (IsGoto(t) && t->opcode != 0x54f) {
            if (Tuple::HasBranchLabel(t) && !(t->flags & 8))
                FgChangeSource(next->succs, b, func);
            Tuple::MoveAfter(last, t);
            FgDeleteBlock(func, next);
            return 1;
        }
        t = FgMakeLabelInBlock(newlabel(), next);
        if (!flag && (func->flags & 0x4800000)) {
            last = Tuple::FindPrevLabelOrInstr(b->last);
            if (last && last->region)
                t->set_region(last->region);
            else
                t->set_region(Tuple::FindNextOpcodeBB(b->first, 0x5a0)->region);
        }
    }
    tls_dcbc = Read_line(last);
    if (Read_line(last))
        tls_dcb0 = Read_line(last) + func->lineBase;
    t = FgMakeGoto(t, b->last);
    if (!flag && (func->flags & 0x4800000)) {
        Tuple *p = Tuple::FindPrevLabelOrInstrBB(t);
        if (!p->region)
            p = Tuple::FindNextOpcodeBB(b->first, 0x5a0);
        t->set_region(p->region);
    }
    return 0;
}

// @ 0x10214950 exact
tagTRACE *__fastcall PogoOptFormTracesCoreImpact(tagTRACE *head, tagBLOCK *first, tagBLOCK *last, tagBLOCK **blocks, int live)
{
    tagBLOCK *b = first;
    unsigned n = 0;
    if (first != last->next) {
        PogoOptState *state = &tls_8;
        __assume(state != 0);                   // keeps the address in a register of its own
        do {
            if (n >= state->blockCount)
                break;
            if (!(b->flags & 1))
                blocks[n++] = b;
            b = b->next;
        } while (b != last->next);
    }
    if (!n)
        return 0;

    int skip = first->number == 1;              // the entry block stays in front
    if (n > 1)
        PogoQuickSortBlocks(blocks, skip, n - skip - 1);

    tagTRACE **tail = &head;
    while (*tail)
        tail = &(*tail)->next;
    unsigned i = 0;
    while (n > 0) {
        while (blocks[i]->flags & 1)
            ++i;
        tagTRACE *trace;
        tagBLOCK *start = blocks[i];
        b = start;
        TRACEBLOCK *node = 0;
        do {
            if (node) {
                node->next = (TRACEBLOCK *)getmem(8, sizeof(TRACEBLOCK));
                node = node->next;
            } else {
                trace = (tagTRACE *)getmem(8, sizeof(tagTRACE));
                *tail = trace;
                trace->live = live;
                tail = &trace->next;
                node = (TRACEBLOCK *)getmem(8, sizeof(TRACEBLOCK));
                trace->blocks = node;
            }
            node->block = b;
            trace->last = node;
            b->flags |= 1;
            --n;
            b->trace = trace;
            b = g_1001d51c(b, first, last, 0x33);
        } while (b);
        node->next = 0;
        b = start;
        do {
            if (b != start) {
                node = (TRACEBLOCK *)getmem(8, sizeof(TRACEBLOCK));
                node->block = b;
                node->next = trace->blocks;
                trace->blocks = node;
                b->flags |= 1;
                --n;
                b->trace = trace;
            }
            b = g_1001d514(b, first, last, 0x33);
        } while (b);
    }
    return head;
}
