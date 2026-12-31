// Finding the conditional moves whose operands are indirect: a branch around a block that holds nothing but one move.
#include "tuple.h"
#include "context.h"
struct tagFUNC;
struct tagBLOCK;


struct tagEDGE {
    tagEDGE *next;                                      // 0x00
    int field_4[2];                                     // 0x04
    tagBLOCK *block;                                    // 0x0c
};

struct tagBLOCK {
    tagBLOCK *next;                                     // 0x00
    int field_4[2];                                     // 0x04
    tagEDGE *successors;                                // 0x0c
    int field_10[3];                                    // 0x10
    Tuple *first;                                       // 0x1c, the last one of the block before
    Tuple *last;                                        // 0x20
};

struct tagGRAPH {
    tagBLOCK *blocks;                                   // 0x00
};

struct tagFUNC {
    int field_0[2];                                     // 0x00
    tagGRAPH *graph;                                    // 0x08
};

void SsaSearchCmovIndirs(tagFUNC *func, tagBLOCK *block, tagBLOCK *moveBlock, Tuple *branch);
void SsaVisitExpressionTree(Tuple *t);

// Whether the flow goes on to one block only, and that is `to`.
static __forceinline bool OnlyLeadsTo(tagBLOCK *from, tagBLOCK *to)
{
    return from->successors && !from->successors->next && from->successors->block == to;
}

static __forceinline bool IsConditionalBranch(Tuple *t)
{
    return t->kind == 0x11
        && (t->condSetterList || t->opcode_u32 == 0x54d
            || (t->opcode_u32 > 0x5bb && t->opcode_u32 < 0x71d && t->opcode_u32 != 0x627 && t->opcode_u32 != 0x63f
                && t->opcode_u32 != 0x6ae && t->opcode_u32 != 0x6af))
        && !(t->flags & 8);
}

// @ 0x1009bd50 forced 0,3,4,24,25,1,2,10,11,12,13,14,15,16,17,18,19,20,21,22,23,26/5,6,7,8,9; conv ?SsaSearchCmovIndirs@@YIXPAUtagFUNC@@PAUtagBLOCK@@1PAVTuple@@@Z dead=0; frame align pad; reg _branch$1 edx
int SsaSearchCmovs(tagFUNC *func)
{
    tlsContext.tls_114bc = 0;
    for (tagBLOCK *block = func->graph->blocks; block; block = block->next) {
        Tuple *last = block->last;
        Tuple *branch = last->ud_link;
        if (!IsConditionalBranch(branch))
            continue;
        tagEDGE *edge = block->successors;
        if (!edge || !edge->next || edge->next->next)
            continue;
        tagBLOCK *moveBlock = edge->block;
        tagBLOCK *join = edge->next->block;
        if (!OnlyLeadsTo(moveBlock, join)) {
            if (!OnlyLeadsTo(join, moveBlock))
                continue;
            moveBlock = join;
            join = edge->block;
        }
        if (last == moveBlock->first && moveBlock->last == join->first)
            SsaSearchCmovIndirs(func, block, moveBlock, branch);
    }
    return tlsContext.tls_114bc != 0;
}

static __forceinline void VisitDefinition(Tuple *leaf)
{
    if (leaf && ((1 << leaf->kind) & 6) && leaf->first->ud_link)
        SsaVisitExpressionTree(leaf->first->ud_link);
}

// @ 0x1009bef0 forced 0,1,2,4,7,5,6~,3,32,34,35,8,9,10,11,12,13,17,26,30,31,27,28,29,33,18,19,20,22,21/14,15,16,23,24,25
int SsaValidateCmovBlock(tagBLOCK *block, Tuple *move)
{
    if (move->opcode_u32 != 0x510)
        return 0;
    Tuple *dst = move->dst;
    Tuple *src = move->src;
    if (dst->kind != 6 && src->kind != 6)
        return 0;
    int count = 0;
    for (Tuple *t = block->first->next; t != block->last; t = t->next) {
        if (t->flags & 1) {
            ++count;
            t->visited = 0;
            if (count > 10)
                return 0;
        }
    }
    move->visited = 1;
    if (dst->kind == 6) {
        VisitDefinition(dst->src);
        VisitDefinition(dst->dst);
    }
    if (src->kind == 6) {
        VisitDefinition(src->src);
        VisitDefinition(src->dst);
    }
    for (Tuple *t = block->first->next; t != block->last; t = t->next) {
        if ((t->flags & 1) && t->kind != 0x16 && !t->visited)
            return 0;
    }
    return 1;
}
