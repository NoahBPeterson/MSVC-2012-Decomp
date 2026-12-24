// Statement dependence graph. Discovery numbers start at one. Only edges
// within the current loop nest participate in its strongly connected components.
#include "tuple.h"

struct tagDD_SCC {
    char field_0[0x10];
    int number, level;
    int field_18;
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first, *end;
    char field_24[8];
    int onStack;
    tagDD_SCC *component;
    char field_34[0x14];
    unsigned discovery, low;
};

struct tagDDEdge {
    char field_0[0x10];
    tagDDEdge *next;
    int field_14;
    Tuple *target;
    int field_1c;
    int level;
    char field_24[8];
    unsigned char excluded;
};

struct Reference {
    char field_0[0x10];
    struct EdgeList *edges;
};

struct EdgeList {
    int field_0;
    tagDDEdge *first;
};

char *getmem(unsigned, unsigned);
class DataDependence {
    static void DD_ClimbStmtDDGraph(tagBLOCK *, int, int *, int *, tagBLOCK **, int *);
    static void DD_PushStmtIntoContainingSCC(tagBLOCK *, tagDD_SCC *);
};

// @ 0x10191200 open 94% regalloc: level spills at entry and the tuple cursor takes ebx instead of a stack slot
void DataDependence::DD_ClimbStmtDDGraph(tagBLOCK *block, int level, int *count,
                                         int *number, tagBLOCK **stack, int *top)
{
    ++*count;
    unsigned index = *count;
    block->discovery = index;
    block->low = index;
    stack[*top] = block;
    ++*top;
    block->onStack = 1;

    for (Tuple *t = block->first->next; t != block->end; t = t->next) {
        Tuple *operand;
        if (t->opcode == 0x512)
            operand = t->src;
        else if (t->opcode == 0x510 && t->dst->kind == 6)
            operand = t->dst;
        else
            operand = 0;
        if (!operand || !operand->prev)
            continue;
        EdgeList *edges = ((Reference *)operand->prev)->edges;
        if (!edges)
            continue;
        for (tagDDEdge *e = edges->first; e; e = e->next) {
            if (e->excluded || e->level < level)
                continue;
            tagBLOCK *next = (tagBLOCK *)e->target->field_2c;
            if (!next->discovery) {
                DD_ClimbStmtDDGraph(next, level, count, number, stack, top);
                block->low = block->low > next->low ? next->low : block->low;
            } else if (next->discovery < block->discovery) {
                if (next->onStack)
                    block->low = block->low > next->discovery ? next->discovery : block->low;
            }
        }
    }

    if (block->discovery == block->low && block->discovery) {
        ++*number;
        tagDD_SCC *scc = (tagDD_SCC *)getmem(0x21, sizeof(tagDD_SCC));
        scc->number = *number;
        scc->level = level;
        tagBLOCK *member;
        do {
            member = stack[--*top];
            member->component = scc;
            DD_PushStmtIntoContainingSCC(member, scc);
            member->onStack = 0;
            member->component->number = *number;
        } while (member != block);
    }
}
