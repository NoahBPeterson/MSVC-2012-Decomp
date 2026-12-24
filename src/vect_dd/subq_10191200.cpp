// Statement dependence graph. Discovery numbers start at one. Only edges
// within the current loop nest participate in its strongly connected components.
#include "tuple.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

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

// @ 0x10191200 forced 0,25,1,3,5,6,24,26,27,28,29,30,7,8,9,23,10,11,12,16,17,18,19,20,21,22,4~,2,13,14,15; frame align pad; prio _block$1 first; reg _block$1 edi; prio _e$1 2; reg _e$1 esi; prio _edges$1 3; reg _edges$1 esi; prio _next$1 4; reg _next$1 ebx; prio _scc$1 5; reg _scc$1 ebx; reg _operand$1 ecx; prio _level$1 6; reg _level$1 ebx; reg _member$1 esi; reg _t$1 eax; reg t435 eax; reg t437 ecx; reg t441 ecx; prio _number$1 7; reg _number$1 esi
void DataDependence::DD_ClimbStmtDDGraph(tagBLOCK *block, int level, int *count,
                                         int *number, tagBLOCK **stack, int *top)
{
    ++*count;
    unsigned index = *count;
    block->discovery = index;
    block->low = index;
    int depth = *top;
    stack[depth] = block;
    *top = depth + 1;
    block->onStack = 1;

    // The original keeps the tuple in its stack slot and loads it from there for the
    // next step; the volatile copy and the barrier give that load and its place.
    Tuple *volatile current;
    for (Tuple *t = block->first->next; current = t, _ReadWriteBarrier(), t != block->end; t = current->next) {
        Tuple *operand;
        if (t->opcode == 0x512)
            operand = t->src;
        else if (t->opcode == 0x510 && t->dst->kind == 6)
            operand = t->dst;
        else
            operand = 0;
        if (!operand)
            continue;
        Reference *reference = (Reference *)operand->prev;
        if (!reference)
            continue;
        EdgeList *edges = reference->edges;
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
            // Read before the store below, as in the original.
            int *counter = *(int *volatile *)&number;
            member->onStack = 0;
            member->component->number = *counter;
        } while (member != block);
    }
}
