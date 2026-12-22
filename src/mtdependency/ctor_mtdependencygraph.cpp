// build: ltcg /Ob1
// Builds the dependencies between the functions to compile from the call graph.
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
struct tagSYMBOL;
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *sym;
};
class MTDependencyGraph {
    tagSYMBOL *symbols;
    tagSYMBOL *first;
    bool hasFirst, ignoreCallGraph;
    int AddEdge(tagSYMBOL *, tagSYMBOL *);
    static bool HasPogoThunk(tagSYMBOL *);
public:
    bool UseCallGraphDependencies();
    MTDependencyGraph(tagSYMBOL *, bool, bool);
};
struct tagCALLGRAPHNODE;
struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;
    int field_4, field_8;
    tagCALLGRAPHNODE *callee;
    int field_10;
    unsigned char flags;
};
struct tagCALLGRAPHNODE {
    int field_0;
    tagSYMBOL *sym;
    int field_8;
    tagCALLGRAPHEDGE *callees;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    char field_24[0x17];
    unsigned field_3b;
    char field_3f[0x19];
    tagCALLGRAPHNODE *node;
    unsigned char instantiationFlags;
    char field_5d[0x23];
    tagSYMBOL *nextEntry;
    char field_84[0x26];
    tagSYMBOL *thunk;
    unsigned flags_ae;
    char field_b2[8];
    long pendingEdges;
};
#pragma pack(pop)
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long *);
bool MTDependencyGraph::HasPogoThunk(tagSYMBOL *sym)
{
    return PogoMasterFlag.value && sym->thunk && (sym->flags_ae & 0x400);
}
// @ 0x100f4950 forced 0,1,2,6,11,12,22,23,24,25,26,7,8,10,13,21,14,15,16,17,19,20,9,18/3,4,5; conv ?AddEdge@MTDependencyGraph@@AAEHPAUtagSYMBOL@@0@Z dead=0
MTDependencyGraph::MTDependencyGraph(tagSYMBOL *syms, bool ignore, bool initializersFirst)
{
    symbols = syms;
    first = 0;
    hasFirst = false;
    ignoreCallGraph = ignore;
    for (tagSYMBOL *sym = syms; sym; sym = sym->nextEntry) {
        if (PogoMasterFlag.value && sym->thunk && (sym->flags_ae & 0x400)) {
            AddEdge(sym->thunk, sym);
        } else if (initializersFirst && (sym->flags & 0x400000)) {
            if (!first) {
                first = sym;
                hasFirst = true;
            }
            InterlockedIncrement(&sym->pendingEdges);
        } else if (UseCallGraphDependencies()) {
            if (sym->node) {
                for (tagCALLGRAPHEDGE *edge = sym->node->callees; edge; edge = edge->next) {
                    tagSYMBOL *callee = edge->callee->sym;
                    if (!(edge->flags & 1) && !(callee->field_3b & 0x400) && !(callee->flags & 0x400000)) {
                        if (HasPogoThunk(callee))
                            callee = callee->thunk;
                        AddEdge(callee, sym);
                    }
                }
            }
        }
        if (!(sym->instantiationFlags & 0x20))
            InterlockedIncrement(&sym->pendingEdges);
    }
}
