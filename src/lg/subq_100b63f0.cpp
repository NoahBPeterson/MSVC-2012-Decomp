// build: ltcg
// Rebuilds the loop forest of a function and what hangs off it (exit blocks, break blocks, landing and sink pads).
#include "tuple.h"

struct tagLOOP;
struct tagBLOCK {
    tagBLOCK *next;                // 0x00
    tagBLOCK *prev;                // 0x04
    char field_8[0x10];
    unsigned flags;                // 0x18
    Tuple *marker;                 // 0x1c
    Tuple *end;                    // 0x20
};
struct tagLOOP {
    tagLOOP *next;                 // 0x00
    tagLOOP *nested;               // 0x04
    char field_8[0xc];
    tagBLOCK *first;               // 0x14
    tagBLOCK *last;                // 0x18
    char field_1c[0x30];
    unsigned flags;                // 0x4c
};
struct tagSYM {
    char field_0[0xa];
    unsigned char flags_a;
    char field_b;
    tagSYM *equiv;
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    tagSYMBOL *entry;              // 0x00
    int field_4;
    tagFLOWGRAPH *graph;           // 0x08
    tagLOOP *loops;                // 0x0c
    char field_10[0xd4];
    unsigned flags;                // 0xe4
};
enum LG_OPTIONS { LG_NONE = 0 };

// The thread's block, by offset. The name sorts first, so the link puts it at offset 0.
struct ThreadBlock {
    char field_0[0xdcbc];
    int lineOffset;                // 0xdcbc
    char field_dcc0[0xed00 - 0xdcc0];
    int maxLoopDepth;              // 0xed00
    int tailsFixed;                // 0xed04
    char field_ed08[0x1073c - 0xed08];
    int pgoMode;                   // 0x1073c
};
extern __declspec(thread) ThreadBlock AllThreadData;

int LgFlowGraphMayHaveLoops(tagFUNC *);
int LgFindLoops(tagFUNC *, int);
tagBLOCK *LgFixupTails(tagLOOP *, tagFUNC *);
int FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
int LgRemoveBreakBlocks(tagLOOP *, tagFUNC *);
int LgRemoveBreakBlocks1(tagLOOP *, tagFUNC *);
int LgZtripTest(tagLOOP *, tagFUNC *);
void LgReexamineZtripTestFlags(tagLOOP *, tagFUNC *);
void LgReexamineZtripTestFlags1(tagLOOP *);
void LgFindExitBlocks(tagLOOP *, tagFUNC *, int);
int LgMakeLandingPad(tagLOOP *, tagFUNC *);
int LgMakeSinkPad(tagLOOP *, tagFUNC *);
int FgFlowOpts(tagFUNC *);
void FgThreadDFOAndFreeDeadCode(tagFUNC *);
void FgFreeDomInfoGraph(tagFLOWGRAPH *);
void FgFindDominatorsGraph(tagFLOWGRAPH *);
void PogoLoopRecogDone(tagFUNC *);

// The original's caller keeps the loop in ecx over this call, which c2 only does when it sees the body
// (src/lg/body_walk.cpp has it with its marker).
__declspec(noinline) void LgFindTryInLoop(tagLOOP *loop)
{
    tagBLOCK *after = loop->last->next;
    for (tagBLOCK *b = loop->first; b != after; b = b->next) {
        for (Tuple *t = b->marker->next; t != b->end; t = t->next) {
            switch (t->opcode) {
            case 0x54b: case 0x54d: case 0x54f: case 0x551: case 0x578:
                loop->flags |= 4;
                return;
            }
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                if (dst->kind == KIND_REG &&
                    ((dst->operandFlags & 0x2000) || (dst->sym->equiv->flags_a & 1))) {
                    loop->flags |= 4;
                    return;
                }
            }
        }
    }
}

// The bodies of the two functions of these names (src/lg/traversal.cpp), inlined once into their caller.
static __forceinline int RemoveBreakBlocks(tagLOOP *loop, tagFUNC *func)
{
    int changed = 0;
    for (; loop; loop = loop->next) {
        changed |= LgRemoveBreakBlocks(loop->nested, func);
        changed |= LgRemoveBreakBlocks1(loop, func);
    }
    return changed;
}

static __forceinline void ReexamineZtripTestFlags(tagLOOP *loop, tagFUNC *func)
{
    for (; loop; loop = loop->next) {
        LgReexamineZtripTestFlags(loop->nested, func);
        LgReexamineZtripTestFlags1(loop);
    }
}

// @ 0x100b63f0 forced 0,2,3,4,5,6,12,17,19,21,22,25,27,30,18,28,26,20,13,14,15,16,1,7,8,9,23,24,10,11/29; frame align on; reg _func$1 edi; reg _changed$1 ebx; reg _loop$1 ecx; reg _b$1 eax; reg t399 eax; reg t400 eax; order 2 1 < 2
void LgBuildLoopGraph(tagFUNC *func, LG_OPTIONS options)
{
    int changed = 0;
    AllThreadData.maxLoopDepth = 0;
    unsigned char flags = (unsigned char)options;
    unsigned char ztrip = flags >> 1 & 1;
    unsigned char findZtrip = flags >> 2 & 1;
    unsigned char thread = flags & 1;
    flags = flags >> 3 & 1;

    if (LgFlowGraphMayHaveLoops(func))
        changed = LgFindLoops(func, findZtrip);
    else
        func->loops = 0;
    for (tagBLOCK *b = func->graph->first; b; b = b->next)
        b->flags &= 0xe7ffffff;
    AllThreadData.tailsFixed = 0;
    if (func->loops) {
        LgFixupTails(func->loops, func);
        if (AllThreadData.tailsFixed) {
            changed = 1;
            FgNumberBlocksHelper(func->graph, func->entry, 1);
            if (func->flags & 0x4800000)
                for (tagLOOP *loop = func->loops; loop; loop = loop->next)
                    LgFindTryInLoop(loop);
        }
    }
    if (RemoveBreakBlocks(func->loops, func)) {
        changed = 1;
        FgNumberBlocksHelper(func->graph, func->entry, 1);
    }
    if (ztrip)
        changed |= LgZtripTest(func->loops, func);
    else
        ReexamineZtripTestFlags(func->loops, func);
    changed |= FgFlowOpts(func);
    if (func->loops) {
        LgFindExitBlocks(func->loops, func, 1);
        changed |= LgMakeLandingPad(func->loops, func);
        changed |= LgMakeSinkPad(func->loops, func);
        if (thread)
            FgThreadDFOAndFreeDeadCode(func);
    }
    if (changed) {
        FgFreeDomInfoGraph(func->graph);
        FgNumberBlocksHelper(func->graph, func->entry, 1);
        FgFindDominatorsGraph(func->graph);
    }
    if (flags && AllThreadData.pgoMode == 2)
        PogoLoopRecogDone(func);
    AllThreadData.lineOffset = 0;
}
