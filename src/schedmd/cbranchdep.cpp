// Mark producers of the conditional branch's second source, recording a one-cycle dependence.
#include "tuple.h"
#include "sym.h"

struct tagDAGNODE;

struct tagDAGEDGE {
    int field_0;
    tagDAGEDGE *next;               // 4
    tagDAGNODE *node;               // 8: producer
    tagDAGNODE *field_c;            // 0xc
    unsigned flags;                 // 0x10
    unsigned short stallCount;      // 0x14
};

struct tagDAGNODE {
    int field_0;
    tagDAGNODE *link;               // 4
    tagDAGEDGE *successors;         // 8
    char field_c[0x1c - 0xc];
    Tuple *atom;                    // 0x1c
    char field_20[0x20];
    unsigned char flags_40;         // 0x40
};

// @ 0x100e6fc0 forced 0,1,2,3,5,6,7,8,9,10,11,19,18,20,21,22,12,13,17~,4/14,15,16
void __fastcall SchmdFindCBranchDep(tagDAGNODE *, tagDAGNODE *second)
{
    tagDAGNODE *branch = second->link;
    unsigned opcode = branch->atom->opcode;
    if (opcode < 0xff || opcode > 0x102)
        return;

    for (tagDAGEDGE *edge = branch->successors; edge; edge = edge->next) {
        if (edge->flags & 1) {
            edge->node->flags_40 |= 2;
            continue;
        }
        if (!(edge->flags & 0x80000))
            continue;
        tagDAGNODE *producer = edge->node;
        if (!(producer->atom->flags & TUPLE_IS_INSTR))
            continue;
        Tuple *src = branch->atom->src->next;
        for (Tuple *dst = producer->atom->dst; dst; dst = dst->next) {
            if ((src->kind == KIND_REG && dst->kind == KIND_REG && src->reg->root == dst->reg->root) ||
                (src->kind == 2 && dst->kind == 2 && src->sym->root == dst->sym->root)) {
                producer->flags_40 |= 2;
                edge->flags |= 1;
                edge->stallCount = 1;
                break;
            }
        }
    }
}
