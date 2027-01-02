// Mark producers of the conditional branch's second source, recording a one-cycle dependence.
#include "dagnode.h"
#include "tuple.h"
#include "sym.h"

struct tagDAGNODE;

// @ 0x100e6fc0 forced 0,1,2,3,5,6,7,8,9,10,11,19,18,20,21,22,12,13,17~,4/14,15,16
void __fastcall SchmdFindCBranchDep(tagDAGNODE *, tagDAGNODE *second)
{
    tagDAGNODE *branch = second->prev;
    unsigned opcode = branch->atom->opcode;
    if (opcode < 0xff || opcode > 0x102)
        return;

    for (tagDAGEDGE *edge = branch->predecessors; edge; edge = edge->nextPred) {
        if (edge->mode & 1) {
            edge->from->flags |= 2;
            continue;
        }
        if (!(edge->mode & 0x80000))
            continue;
        tagDAGNODE *producer = edge->from;
        if (!(producer->atom->flags & TUPLE_IS_INSTR))
            continue;
        Tuple *src = branch->atom->src->next;
        for (Tuple *dst = producer->atom->dst; dst; dst = dst->next) {
            if ((src->kind == KIND_REG && dst->kind == KIND_REG && src->reg->root == dst->reg->root) ||
                (src->kind == 2 && dst->kind == 2 && src->sym->root == dst->sym->root)) {
                producer->flags |= 2;
                edge->mode |= 1;
                edge->latency = 1;
                break;
            }
        }
    }
}
