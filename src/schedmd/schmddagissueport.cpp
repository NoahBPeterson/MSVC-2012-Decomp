// Target-specific scheduling: the issue port of a dependence-graph node.
#include "tuple.h"
#include "context.h"

struct tagDAGNODE {
    int field_0;
    int field_4;
    void *successors;
    void *predecessors;
    tagDAGNODE *field_10;
    unsigned short field_14;
    unsigned short field_16;
    int field_18;
    Tuple *atom;                    // 0x1c
};

// The thread-local decoder and the instruction port table.
struct OpInfo { int field_0, field_4, ports; };

static __forceinline OpInfo *table()
{
    // Keep the decoder base separate from the table field, as in fuid.cpp.
    CContext *state = &tlsContext;
    __assume(state != 0);
    return ((OpInfo *&)state->opInfo);
}

static __forceinline int ports(unsigned opcode)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return ((OpInfo *&)state->opInfo)[opcode].ports;
}
int SchmdPortCallbacks(Tuple *atom);
int SchmdHasMemoryAccesses(Tuple *atom, int scanDst, int scanSrc);

// @ 0x10253ab0 exact
int __fastcall SchmdDagIssuePort(tagDAGNODE *node)
{
    Tuple *atom = node->atom;
    if (!atom)
        return 0x30;
    unsigned opcode = atom->opcode;
    // The memory path tests both destination and source operands.
    int port;
    if (!(opcode < 0x4f5 ? ports(opcode) : 0))
        port = 0x30;
    else if ((opcode < 0x4f5 ? ports(opcode) : 0) & 0x20000)
        port = SchmdPortCallbacks(atom);
    else {
        if (SchmdHasMemoryAccesses(atom, 1, 1) && ((opcode < 0x4f5 ? ports(opcode) : 0) & 0xf000))
            port = (opcode < 0x4f5 ? ports(opcode) : 0) >> 8;
        else
            port = opcode < 0x4f5 ? ports(opcode) : 0;
        port &= 0xf0;
    }
    return port;
}
