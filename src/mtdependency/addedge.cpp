// Adds a directed dependency edge between two symbols and increments the target's in-degree.
#include "context.h"
struct tagSYMBOL;

struct tagSYMLIST {
    tagSYMLIST *next; // 0x00
    tagSYMBOL *sym;   // 0x04
};

#pragma pack(push, 2)
struct tagSYMBOL {
    char pad_00[0xba];
    long indegree;    // 0xba
    tagSYMLIST *deps; // 0xbe
};
#pragma pack(pop)

template <class T>
T *__fastcall MscListNew(int pool, T **head);

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long *addend);

class MTDependencyGraph {
private:
    int AddEdge(tagSYMBOL *from, tagSYMBOL *to);
};

// @ 0x100f4a40 exact
int MTDependencyGraph::AddEdge(tagSYMBOL *from, tagSYMBOL *to)
{
    tagSYMLIST *node = MscListNew<tagSYMLIST>(4, &tlsContext.freeSymLists);
    node->sym = to;
    node->next = from->deps;
    from->deps = node;
    return InterlockedIncrement(&to->indegree);
}
