#include "fesymbol.h"
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    char field_4[0x88];
    unsigned index : 31;
};
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;
class CallGraph {
    unsigned count;
    tagCALLGRAPHNODE **nodes;
    unsigned field_8, revision;
    void IdentifyEntryPoints();
public:
    void AssignTopologicalNodeIndices();
};

// @ 0x10137520 exact
void CallGraph::AssignTopologicalNodeIndices()
{
    unsigned index = 1;
    for (tagCALLGRAPHNODE *node = CGnodes.value; node; node = node->next)
        node->index = 0;
    for (tagSYMBOL *entry = Eentry_list.value; entry; entry = entry->nextEntry) {
        tagCALLGRAPHNODE *node = entry->node;
        if (node) {
            node->index = index++;
            nodes[node->index] = node;
        }
    }
    IdentifyEntryPoints();
    ++revision;
}
