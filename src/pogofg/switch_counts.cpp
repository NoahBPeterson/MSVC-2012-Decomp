// The counts of a profiled switch, put on its block and the arcs to its cases.
#include "context.h"
struct tagBLOCK;

// An arc of the flow graph.
struct tagARC {
    tagARC *next;                        // the block's next successor
    char pad_4[0x14];
    __int64 count;                       // 0x18
    unsigned char counted;               // 0x20
};

struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[8];
    tagARC *successors;                  // 0xc
    char pad_10[0xa8];
    int number;                          // 0xb8
    unsigned char counted;               // 0xbc
    char pad_bd[0x13];
    __int64 count;                       // 0xd0
};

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

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;                          // 8
    char pad_c[0x30];
    Label *defaultLabel;                 // 0x3c
    SwitchCase *cases;                   // 0x40
};

// What the probe of a switch carries.
struct tagPROBEINFO {
    char pad_0[0x1c];
    __int64 *total;                      // 0x1c, how often the switch ran
    int kind;                            // 0x20, 4: the cases are counted, the switch itself is not
    char pad_24[4];
    Tuple *switchTuple;                  // 0x28
    char pad_2c[4];
    __int64 defaultCount;                // 0x30
};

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
        t = probe->switchTuple;
    if (probe->kind != 4) {
        if (t->defaultLabel) {
            tagARC *arc = FIND(block, t->defaultLabel);
            if (arc) {
                arc->count = probe->defaultCount;
                arc->counted = 1;
            }
        }
        if (!block->counted) {
            block->count = *probe->total;
            block->counted = 1;
            if (tlsContext.tls_1086c[n])
                block->count += tlsContext.tls_10878[n];
        } else if (tlsContext.blockEntered[n]) {
            if (tlsContext.blockLeft[n] != *probe->total)
                tlsContext.badCounts = 1;
        } else if (tlsContext.tls_1086c[n]) {
            if (block->count - tlsContext.tls_10878[n] != *probe->total)
                tlsContext.badCounts = 1;
        } else if (block->count != *probe->total) {
            tlsContext.badCounts = 1;
        }
    }
    for (SwitchCase *c = t->cases; c; c = c->next) {
        tagARC *arc = FIND(block, c->label);
        if (!arc->counted) {
            arc->count = 0;
            arc->counted = 1;
        }
        arc->count += *c->count;
    }
    for (tagARC *arc = block->successors; arc; arc = arc->next) {
        if (!arc->counted) {
            arc->count = 0;
            arc->counted = 1;
        }
    }
}
