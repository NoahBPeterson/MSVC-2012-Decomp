// Settles what an outlined function owes: new dependencies, waiting functions and the parent's count.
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
    bool DoOutlineFunctionBookKeeping(tagSYMBOL *);
public:
    MTDependencyGraph(tagSYMBOL *, bool, bool);
};
struct tagFUNC {
    char field_0[0xe8];
    unsigned flags;
};
struct OutlineInfo {
    tagFUNC *func;
    int field_4;
    char field_8[0x10];
    long *pending;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0xb2];
    OutlineInfo *outline;
};
#pragma pack(pop)
template<class T> class WorkQueueBase {
public:
    void Enqueue(T);
};
class WorkQueue : public WorkQueueBase<tagSYMBOL *> {};
extern AccessControlled<WorkQueue *, ValidateNoWorkerWrite> g_WorkQueue;
struct tagCALLGRAPHNODE;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern "C" long _InterlockedDecrement(volatile long *);
#pragma intrinsic(_InterlockedDecrement)
struct CContext {
    char field_0[0x11560];
    tagSYMLIST *waiting;
};
extern __declspec(thread) CContext tls_8;
extern __declspec(thread) int tls_dd00;
// @ 0x100937b0 forced 0,7,6,8,9,11,12,13,16/1,2,3,4,5,10,14,15; conv ?AddEdge@MTDependencyGraph@@AAEHPAUtagSYMBOL@@0@Z dead=0
bool MTDependencyGraph::DoOutlineFunctionBookKeeping(tagSYMBOL *sym)
{
    bool isNew;
    if (sym->outline && (sym->outline->func->flags & 0x400000)) {
        isNew = true;
        if (CGnodes.value && !tls_dd00) {
            for (tagSYMLIST *link = tls_8.waiting; link; link = link->next)
                AddEdge(link->sym, sym);
        }
    } else {
        isNew = false;
    }
    CContext *state = &tls_8;
    __assume(state != 0);
    for (tagSYMLIST *link = state->waiting; link; link = link->next)
        g_WorkQueue.value->Enqueue(link->sym);
    if (!isNew) {
        OutlineInfo *outline = sym->outline;
        if (outline && outline->field_4)
            _InterlockedDecrement(outline->pending);
    }
    return isNew;
}
