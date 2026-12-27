// Decode K8 issue flags. A memory source takes precedence over a memory destination.
#include "tuple.h"
#include "context.h"

struct tagDAGNODE {
    char field_0[0x1c];
    Tuple *atom;                    // 0x1c
};
struct OpInfo {
    int field_0;
    int field_4;
    int field_8;
};

int SchmdDecoderCallbacks(Tuple *atom);

static __forceinline int hasMemory(Tuple *e)
{
    for (; e; e = e->next) {
        unsigned char kind = e->kind;
        if (kind == 6 || ((1u << kind) & 0x18) || kind == 2)
            return 1;
    }
    return 0;
}

// @ 0x100e5d80 forced 0,1,2,3,5,10,11,6,7,8,9,13,14,19,15,16,17,18,20,21,23,24,26,12,22,4,25
int __fastcall SchmdDagDecoder(tagDAGNODE *node)
{
    Tuple *atom = node->atom;
    if (!atom)
        return 0;
    unsigned opcode = atom->opcode;
    if (!opcode || opcode >= 0x4f5)
        return 0;
    int flags = ((OpInfo *&)tlsContext.opInfo)[opcode].field_4;
    if (flags & 0x40)
        return SchmdDecoderCallbacks(atom);
    int srcMem = hasMemory(atom->src);
    int dstMem = hasMemory(atom->dst);
    int shift = srcMem ? 2 : dstMem ? 4 : 0;
    return (flags >> shift) & 3;
}
