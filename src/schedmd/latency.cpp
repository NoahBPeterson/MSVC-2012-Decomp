// Target-specific scheduling: a dependence-graph node's latency.
#include "tuple.h"

struct tagDAGNODE {
    char fill_0[0x1c];
    Tuple *atom;
};

int SchmdLatencyCallbacks(Tuple *atom);

struct OpInfo {
    int latency;    // signed base and memory adjustment in the low two bytes, callback flag in bit 16
    int field_4;
    int field_8;
};
extern __declspec(thread) OpInfo *tls_11cb4;

static __forceinline int LatencyInfo(unsigned opcode)
{
    return opcode < 0x4f5 ? tls_11cb4[opcode].latency : 0;
}

static __forceinline bool NeedsLatency(unsigned char kind)
{
    return kind == 6 || ((1u << kind) & 0x18) != 0 || kind == 2;
}

// Does the atom read or write a register that makes it touch memory for latency purposes?
static __forceinline int TouchesMemory(Tuple *atom)
{
    int mem = 1;
    Tuple *p = atom->dst;
    while (p) {
        if (NeedsLatency(p->kind))
            return mem;
        p = p->next;
    }
    p = atom->src;
    while (p) {
        if (NeedsLatency(p->kind))
            return mem;
        p = p->next;
    }
    return 0;
}

// @ 0x100e4820 forced 0,2,7,3,4,5,6,8,13,9,10,11,12,14,15,16,18,19,28,29,20,21,23,24,25,26,27,17,22,1
int __fastcall SchmdDagLatency(tagDAGNODE *node)
{
    Tuple *atom = node->atom;
    if (!atom)
        return 0;
    int mem = TouchesMemory(atom);
    unsigned opcode = (unsigned)atom->opcode;
    int extra = 0;
    int desc = LatencyInfo(opcode);
    if (desc & 0x10000)
        return SchmdLatencyCallbacks(atom) + 1;
    int descAgain = LatencyInfo(opcode);
    if (mem)
        extra = (char)(LatencyInfo(opcode) >> 8);
    return (char)descAgain + 1 + extra;
}
