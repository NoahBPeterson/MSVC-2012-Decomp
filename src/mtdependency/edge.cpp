// mtdependency.obj: dependency-edge bookkeeping.
#include "context.h"

#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_0[0xba];
    long refcount;                                     // +0xba
};
#pragma pack(pop)

struct EdgeNode {
    EdgeNode *next;                                    // 0
    tagSYMBOL *sym;                                    // 4
};

extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long *);

#pragma pack(push, 1)
class MTDependencyGraph {
    char pad_0[0xbe];
    EdgeNode *head;                                    // +0xbe

    int RemoveEdge(tagSYMBOL *a, tagSYMBOL *b);
};
#pragma pack(pop)

// @ 0x101d7a10 exact
int MTDependencyGraph::RemoveEdge(tagSYMBOL *a, tagSYMBOL *b)
{
    MTDependencyGraph *self = (MTDependencyGraph *)a;
    EdgeNode *node = self->head;
    EdgeNode *prev = 0;
    while (node) {
        EdgeNode *next = node->next;
        if (node->sym == b) {
            if (prev)
                prev->next = next;
            else
                self->head = next;
            EdgeNode **free = (EdgeNode **)((char *)&tlsContext.freeSymLists);
            node->next = *free;
            *free = node;
            InterlockedDecrement(&b->refcount);
        }
        prev = node;
        node = next;
    }
    return b->refcount;
}
