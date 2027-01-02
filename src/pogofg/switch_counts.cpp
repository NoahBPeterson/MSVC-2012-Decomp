// The counts of a profiled switch, put on its block and the arcs to its cases.
#include "probeinfo.h"
#include "arc.h"
#include "block.h"
#include "context.h"
#include "tuple.h"

// An arc of the flow graph.
// A label, and the operand that names one: +0x18 of the operand is the label, +0x28 of the label its block.
struct Label {
    char pad_0[0x18];
    Label *target;                       // 0x18
    char pad_1c[0xc];
    tagBLOCK *block;                     // 0x28
};

struct SwitchCase {
    int field_0;
    SwitchCase *next;                    // 4
    char pad_8[0x10];
    Label *label;                        // 0x18
    char pad_1c[4];
    __int64 *count;                      // 0x20
};

// What the probe of a switch carries.

struct tagGRAPHEDGE;
struct tagGRAPHNODE;
tagGRAPHEDGE *__fastcall GrFindEdge(tagGRAPHNODE *from, tagGRAPHNODE *to);
static __forceinline tagBLOCK *BlockOf(Label *l) { return l->target->block; }
#define FIND(b, l) ((tagARC *)GrFindEdge((tagGRAPHNODE *)(b), (tagGRAPHNODE *)BlockOf(l)))

// @ 0x1020c280 exact
void __fastcall PogoFgGatherSwitchCounts(tagBLOCK *block, Tuple *t, tagPROBEINFO *probe)
{
    int n = block->number;
    if (t->opcode == 0x103)
        t = probe->branch.probe;
    if (probe->value.kind != 4) {
        if (t->defaultLabel) {
            tagARC *arc = FIND(block, (Label *)t->defaultLabel);
            if (arc) {
                arc->count = probe->value.defaultCount;
                arc->counted = 1;
            }
        }
        if (!block->counted) {
            block->count = *probe->value.totals;
            block->counted = 1;
            if (tlsContext.tls_1086c[n])
                block->count += tlsContext.tls_10878[n];
        } else if (tlsContext.blockEntered[n]) {
            if (tlsContext.blockLeft[n] != *probe->value.totals)
                tlsContext.badCounts = 1;
        } else if (tlsContext.tls_1086c[n]) {
            if (block->count - tlsContext.tls_10878[n] != *probe->value.totals)
                tlsContext.badCounts = 1;
        } else if (block->count != *probe->value.totals) {
            tlsContext.badCounts = 1;
        }
    }
    for (SwitchCase *c = (SwitchCase *)t->cases; c; c = c->next) {
        tagARC *arc = FIND(block, c->label);
        if (!arc->counted) {
            arc->count = 0;
            arc->counted = 1;
        }
        arc->count += *c->count;
    }
    for (tagARC *arc = block->successors; arc; arc = arc->nextOut) {
        if (!arc->counted) {
            arc->count = 0;
            arc->counted = 1;
        }
    }
}
