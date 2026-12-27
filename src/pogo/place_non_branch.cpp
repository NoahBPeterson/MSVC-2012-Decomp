// build: ltcg
// Places the probes that do not belong to branches: at calls, at exception handlers and at the function's entry.
// PogoIsLocalUnwind and GrFindEdge are here too, because the code relies on the registers they leave alone.
#include "probe_info.h"
#include "context.h"

CHECKED_READ(line)

enum { OP_CALL_INTRINSIC = 0x549, OP_EXCEPT_ENTRY = 0x56f };

__declspec(noinline) int __fastcall PogoIsLocalUnwind(Tuple *t)
{
    if (t->kind == KIND_INTRINSIC) {
        if (t->intrinsic == 0xb94)
            return 1;
    } else if (t->kind == KIND_CALL && ProbeOf(t) && ProbeOf(t)->kind == PROBE_EXCEPT && (ProbeOf(t)->placed.flags & 8)) {
        return 1;
    }
    return 0;
}

// The real body is in graph/links.cpp.
struct tagGRAPHEDGE {
    tagGRAPHEDGE *nextOut;
    tagGRAPHEDGE *nextIn;
    tagGRAPHNODE *source;
    tagGRAPHNODE *sink;
};
struct tagGRAPHNODE {
    int field_0[2];
    tagGRAPHEDGE *incoming;
    tagGRAPHEDGE *outgoing;
};
__declspec(noinline) tagGRAPHEDGE *__fastcall GrFindEdge(tagGRAPHNODE *source, tagGRAPHNODE *sink)
{
    for (tagGRAPHEDGE *edge = source->outgoing; edge; edge = edge->nextOut)
        if (edge->sink == sink)
            return edge;
    return 0;
}

// The thread's state, reached through an address of its own.
static __forceinline CContext *Block()
{
    CContext *block = &tlsContext;
    __assume(block != 0);
    return block;
}

// The probe made next gets the line of t.
static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    ((unsigned &)Block()->line) = Read_line(t);
    if (Read_line(t))
        ((unsigned &)Block()->sourceLine) = Read_line(t) + func->firstLine;
}

// @ 0x10205870 forced conv ?PogoProbeExcept@@YIXPAUtagFUNC@@PAUtagBLOCK@@PAVTuple@@@Z dead=0,1; conv ?PogoProbeCall@@YIXPAUtagBLOCK@@PAVTuple@@@Z dead=0; conv ?PogoProbeExceptEntry@@YIXPAUtagFUNC@@PAVTuple@@@Z dead=0; conv ?FgInsertSafeAirlockBlock2@@YIPAUtagBLOCK@@PAUtagFUNC@@PAUtagARC@@PAU1@2PAPAU1@@Z dead=4; shrinkwrap off; frame align pad; reg t602 eax
void __fastcall PogoPlaceNonBranchProbes(tagFUNC *func)
{
    PogoProbeEntry(func);
    tagBLOCK *next;
    for (tagBLOCK *block = func->graph->first; block; block = next) {
        next = block->next;
        int calls = 0;
        for (Tuple *t = block->last->prev; t != block->first; t = t->prev) {
            if (IsProbe(t))
                continue;
            if ((t->kind == KIND_PRAGMA || PogoIsLocalUnwind(t)) && ProbeOf(t)) {
                SetLine(func, t);
                PogoProbeExcept(func, block, t);
            } else if ((t->kind == KIND_CALL || t->opcode == OP_CALL_INTRINSIC) && PogoCallNeedsProbes(t)) {
                calls = 1;
                SetLine(func, t);
                PogoProbeCall(block, t);
            } else if (t->opcode == OP_CATCHRET) {
                SetLine(func, t);
                Tuple *target = TargetOf(t);
                tagARC *arc = (tagARC *)GrFindEdge((tagGRAPHNODE *)block, (tagGRAPHNODE *)BlockOf(target));
                tagBLOCK *landing = FgInsertSafeAirlockBlock2(func, arc, block, BlockOf(target), 0);
                RgnSetRegionBlock(landing, target->region);
                PogoProbeExceptEntry(func, landing->first->next->next->next);
            } else if (t->opcode == OP_EXCEPT_ENTRY) {
                SetLine(func, t);
                PogoProbeExceptEntry(func, t->next);
            }
        }
        if (calls) {
            // The probes at the end of the block get a block of their own.
            Tuple *first = block->last;
            while (!(IsProbe(first) && ProbeOf(first)->kind == PROBE_CALL_AFTER))
                first = first->prev;
            tagBLOCK *rest = FgSplitBlock(func, block, first);
            rest->succs = block->succs;
            block->succs = 0;
            for (tagARC *arc = rest->succs; arc; arc = arc->nextSucc)
                arc->source = rest;
            FgAddArc(func, block, rest);
            block->flags |= 0x10;
        }
    }
    FgNumberBlocksHelper(func->graph, func->symbol, 1);
}
