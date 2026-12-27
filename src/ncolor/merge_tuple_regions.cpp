// build: ltcg
// Merge two ordered lists of inclusive ranges. A caller retaining the input
// list requests copies of the nodes that have to be inserted.
#include "context.h"
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};
struct tagBLOCK;
struct BlockNest {
    BlockNest *next;
    char pad_4[8];
    tagBLOCK *nested;
};
struct tagBLOCK {
    char pad_0[0xc];
    BlockNest *nests;
};

char *getmem(unsigned, unsigned);

// As in walks.cpp, the link can see what the successor check preserves.
__declspec(noinline) int NColBlIsSucc(tagBLOCK *succ, tagBLOCK *block)
{
    for (BlockNest *edge = block->nests; edge; edge = edge->next)
        if (edge->nested == succ)
            return 1;
    return 0;
}

static __forceinline tagNCOLTUPRGN *copyRange(unsigned start, unsigned end)
{
    tagNCOLTUPRGN *copy = (tagNCOLTUPRGN *)getmem(8, sizeof(tagNCOLTUPRGN));
    copy->start = start;
    copy->end = end;
    return copy;
}

// @ 0x10187210 forced 0,1,2,3,9,19,20,29,30,31,32,5,6,14,15,16,39,12,13,10,11,23,34,25,7,8,22,43,44,33,17,18,40,41,42,47,35,36,37,45,21,26,27,28,46,4,24,38~; shrinkwrap off; speed off; counts entry=1000 fill bi@5.1=0:2
void NColMergeTupleRegions(tagNCOLTUPRGN **head, tagNCOLTUPRGN *src, int copy)
{
    while (src) {
        tagNCOLTUPRGN *next = src->next;
        unsigned start = src->start;
        unsigned end = src->end;
        unsigned limit;
        for (;;) {
            if (!*head)
                break;
            tagNCOLTUPRGN *cur = *head;
            unsigned low = cur->start;
            limit = cur->end;
            if (low > end) {
                unsigned a = tlsContext.blockOf[end];
                unsigned b = tlsContext.blockOf[low];
                if (end + 1 == low &&
                    (a == b || NColBlIsSucc(tlsContext.blocks[b], tlsContext.blocks[a]))) {
                    (*head)->start = start;
                } else {
                    if (copy) {
                        tagNCOLTUPRGN *newNode = copyRange(start, end);
                        newNode->next = *head;
                        (*head)->prev = newNode;
                        *head = newNode;
                    } else {
                        src->next = *head;
                        (*head)->prev = src;
                        *head = src;
                    }
                    limit = end;
                }
                break;
            }
            if (low <= start && start <= limit) {
                if (end > limit)
                    (*head)->end = limit = end;
                break;
            }
            if (low < start) {
                head = &(*head)->next;
                continue;
            }
            (*head)->start = start;
            if (limit < end)
                (*head)->end = limit = end;
            break;
        }
        if (!*head) {
            if (copy) {
                tagNCOLTUPRGN *newNode = copyRange(start, end);
                newNode->prev = *head;
                *head = newNode;
            } else {
                src->next = 0;
                src->prev = *head;
                *head = src;
            }
        } else {
            // A touching range needs an edge only when it crosses a block boundary.
            for (tagNCOLTUPRGN *tail = (*head)->next; tail; tail = tail->next) {
                if (tail->start > limit + 1)
                    break;
                if (tail->start == limit + 1) {
                    unsigned b = tlsContext.blockOf[limit + 1];
                    unsigned a = tlsContext.blockOf[limit];
                    if (b != a && !NColBlIsSucc(tlsContext.blocks[b], tlsContext.blocks[a]))
                        break;
                }
                (*head)->next = tail->next;
                if (tail->next)
                    tail->next->prev = *head;
                if (tail->end >= limit) {
                    (*head)->end = tail->end;
                    break;
                }
            }
        }
        src = next;
    }
}
