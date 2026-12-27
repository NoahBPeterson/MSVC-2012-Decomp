struct tagCGNLIST {
    int fields[3];
};
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    char field_4[0xf8];
    unsigned field_fc_0 : 2;
    unsigned sccState : 2;
    unsigned field_fc_4 : 28;
};


template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e5f50;
class ValidateNoWorkerWrite;
struct tagCGNSCC;
extern AccessControlled<tagCGNSCC *, ValidateNoWorkerWrite> CGNodeSccs;
class ValidateNoWorkerWrite;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
void CgNodeStackInit(tagCGNLIST *stack, unsigned long size);
void CgIdentifySccNode(tagCALLGRAPHNODE *node, tagCGNLIST *stack);

// Finds the groups of functions that call each other, from every node not visited yet.
// @ 0x1013ade0 forced 0,4,1,2,3,5
void CgIdentifyStronglyConnectedComponents()
{
    tagCGNLIST stack;
    g_103e5f50.value = 0;
    CGNodeSccs.value = 0;
    CgNodeStackInit(&stack, 16);
    for (tagCALLGRAPHNODE *n = CGnodes.value; n; n = n->next)
        if (!n->sccState)
            CgIdentifySccNode(n, &stack);
}
