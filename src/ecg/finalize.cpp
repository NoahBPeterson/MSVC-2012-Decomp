// ecg.obj: the last steps on the extended call graph.

struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;              // 0: the list of all nodes
    char field_4[0xb3 - 4];
    unsigned char flags_b3;              // 0xb3: bit 1 says the node has call sites left to add
    char field_b4[0xf4 - 0xb4];
    unsigned short countF4;              // 0xf4
    unsigned short countF6;              // 0xf6
    char field_f8[4];
    unsigned flags_fc;                   // 0xfc
};

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;     // CGnodes: all nodes of the call graph

void ECGAddCallGraphEdges(tagCALLGRAPHNODE *node);
void CgIdentifyRecursion();

// Adds the call edges still owed by the nodes that have some, clears what says so, and finds the recursion.
// @ 0x1013ab50 forced 0,5,1,4,2,3,6
void ECGFinalizeExtendedCallGraph()
{
    for (tagCALLGRAPHNODE *node = CGnodes.value; node; node = node->next) {
        if (node->flags_b3 & 2 && node->countF4 != node->countF6)
            ECGAddCallGraphEdges(node);
        node->flags_fc &= ~0xc;
    }
    CgIdentifyRecursion();
}
