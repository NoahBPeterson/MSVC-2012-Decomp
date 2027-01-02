// Adds a directed dependency edge between two symbols and increments the target's in-degree.
#include "symlist.h"
#include "fesymbol.h"
#include "context.h"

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
    node->symbol = to;
    node->next = from->deps;
    from->deps = node;
    return InterlockedIncrement((long *)&to->indegree);
}
