// Target-specific scheduling: what the dependence graph costs, a node's throughput and an edge's register stall.
#include "tuple.h"      // Tuple; tagSYM
#include "symtab.h"     // tls_850; tagGLOBALSTATE

// The dependence-graph structures, with the field offsets used by 17.00.61030 (sched/atoms.cpp has the same shapes).
// The edge's count at 0x14 is one 16-bit value here, where atoms.cpp reads the same bytes one by one.
struct tagDAGNODE;

struct tagDAGEDGE {
    int field_0;                    // 0
    tagDAGEDGE *next;               // 4
    tagDAGNODE *node;               // 8
    tagDAGNODE *field_c;            // 0xc
    int field_10;                   // 0x10
    unsigned short stallCount;      // 0x14
    unsigned short field_16;        // 0x16
};

struct tagDAGNODE {
    int field_0;
    int field_4;
    tagDAGEDGE *successors;         // 8
    tagDAGEDGE *predecessors;       // 0xc
    tagDAGNODE *field_10;           // 0x10
    unsigned short field_14;        // 0x14
    unsigned short field_16;        // 0x16
    int field_18;
    Tuple *atom;                    // 0x1c
    int field_20;
    unsigned short count_a;         // 0x24
    unsigned short field_26;
    unsigned short count_b;         // 0x28
    unsigned short field_2a;
    int heuristic;                  // 0x2c
    int priority;                   // 0x30
    int position;                   // 0x34
    int field_38;
    unsigned char field_3c;         // 0x3c
    unsigned char field_3d;
    unsigned short func_unit;       // 0x3e
};

int SchAtomLoadToUseStall(tagDAGEDGE *edge, tagSYM *sym);
int SchAtomCCFlagStall(tagDAGEDGE *edge, tagSYM *sym);
int SchmdAgiStall(tagDAGEDGE *edge, tagSYM *sym);
int SchmdThroughputCallbacks(Tuple *atom);
int SchmdHasMemoryAccesses(Tuple *atom, int a, int b);

// The scheduler's description of each tuple opcode: 0x4f5 entries of 12 bytes. Of the dword at +4 the low byte and
// the byte above are counts, and bit 0x10000 says to ask SchmdThroughputCallbacks instead.
struct OpInfo {
    int field_0;
    int field_4;
    int field_8;
};
extern __declspec(thread) void *tls_11cb4;         // points at the OpInfo table
extern int tls_index;

// Raise the edge's count to the target's stall cycles for one register true dependence: the load-to-use and
// condition-code stalls when the generic stall model is on, the AGI stall always. An atom of opcode 0x517 at the
// consumer sets the count to 0.
// @ 0x10253900 exact
void __fastcall SchmdAdjustRegTrueDepStall(tagDAGEDGE *edge, tagSYM *, tagSYM *sym)
{
    int stall = edge->node->field_3c;
    if (tls_850->flags_398 & 0x40)      // the generic (machine-independent) stall model
        stall += SchAtomLoadToUseStall(edge, sym) + SchAtomCCFlagStall(edge, sym);
    stall += SchmdAgiStall(edge, sym);
    if (edge->node->atom->opcode == 0x517)
        edge->stallCount = 0;
    else if (stall > edge->stallCount)
        edge->stallCount = stall;
}

// The throughput of a node: 0 without an atom; one more than the callback's answer where the table says so; else one
// more than the table's low count, plus its second count where the instruction touches memory. The table is read
// again at each use, as the original does, and an opcode past the end reads as the zero of `extra`.
// @ 0x10253be0 exact
int __fastcall SchmdDagThroughput(tagDAGNODE *node)
{
    Tuple *atom = node->atom;
    if (!atom)
        return 0;
    unsigned opcode = (unsigned)atom->opcode;
    int extra = 0;
    int desc = opcode < 0x4f5 ? ((OpInfo *)tls_11cb4)[opcode].field_4 : extra;
    if (desc & 0x10000)
        return SchmdThroughputCallbacks(atom) + 1;
    int mem = SchmdHasMemoryAccesses(atom, 1, 1);
    int descAgain = opcode < 0x4f5 ? ((OpInfo *)tls_11cb4)[opcode].field_4 : extra;
    if (mem != 0)
        extra = (char)((opcode < 0x4f5 ? ((OpInfo *)tls_11cb4)[opcode].field_4 : extra) >> 8);
    return (char)descAgain + 1 + extra;
}
