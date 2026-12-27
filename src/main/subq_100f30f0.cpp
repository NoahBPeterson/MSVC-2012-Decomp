// build: /EHs-c-
// Compiles all functions on several threads: queues them by their dependencies, starts the workers, waits for them and
// prints the summary of the times. The std classes are declared by hand so that their members stay calls.
#include "pool.h"
#include <utility>

struct tagSYMBOL;
struct tagCALLGRAPHNODE;
union _LARGE_INTEGER {
    struct { unsigned LowPart; long HighPart; } u;
    __int64 QuadPart;
};

namespace std {

template <class _Ty> struct less;

template <class _Val, class _Void> struct _Tree_node;

template <class _Val, class _Alloc> struct _Tree_base_types {
    typedef _Tree_node<_Val, void *> *_Nodeptr;
};

template <bool _Al_has_storage, class _Types> class _Tree_alloc {
public:
    typedef typename _Types::_Nodeptr _Nodeptr;
    __forceinline ~_Tree_alloc() { _Freeheadnode(_Myhead); }
    void _Freeheadnode(_Nodeptr _Pnode);
    _Nodeptr _Myhead;
    unsigned _Mysize;
};

template <class _Kty, class _Ty, class _Pr, class _Alloc, bool _Mfl> class _Tmap_traits {
public:
    typedef pair<const _Kty, _Ty> value_type;
    typedef _Alloc allocator_type;
};

template <class _Traits> class _Tree
    : public _Tree_alloc<false, _Tree_base_types<typename _Traits::value_type, typename _Traits::allocator_type> > {
public:
    __forceinline ~_Tree() { _Tidy(); }
protected:
    void _Tidy();
};

template <class _Kty, class _Ty, class _Pr, class _Alloc> class map
    : public _Tree<_Tmap_traits<_Kty, _Ty, _Pr, _Alloc, false> > {
public:
    __forceinline ~map() {}
};

} // namespace std

typedef std::pair<_LARGE_INTEGER, _LARGE_INTEGER> Timing;
typedef std::map<tagSYMBOL *, Timing, std::less<tagSYMBOL *>, UTCPoolAllocator<48, std::pair<tagSYMBOL *, Timing> > >
    TimingMap;

template <class T> class WorkQueueBase {
public:
    ~WorkQueueBase();
    void Start();
    void Stop();
    void Drain(unsigned long timeout);
    char field_0[0x44];
};
class WorkQueue : public WorkQueueBase<tagSYMBOL *> {
public:
    WorkQueue();
    __forceinline ~WorkQueue() {}
    TimingMap timings;                              // 0x44
    int field_4c[2];
};
class MTDependencyGraph {
public:
    MTDependencyGraph(tagSYMBOL *entries, bool noDependencies, bool useCallGraph);
    void Schedule();
    bool MarkFirstInitializerReady();
    int field_0[2];
    bool hasInitializers;                           // 0x08
};
class ThreadPool {
public:
    struct Thread;
    void CreateWorkers(void (__fastcall *worker)(Thread *), unsigned count);
    void WaitForWorkers(unsigned long timeout);
};
struct MEMALLO {
    static void __fastcall ReserveMemoryAllocatorSlots(unsigned long count);
};

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<WorkQueue *, ValidateNoWorkerWrite> g_WorkQueue;
extern AccessControlled<MTDependencyGraph *, ValidateNoWorkerWrite> g_MTDependencyGraph;
extern AccessControlled<ThreadPool *, ValidateNoWorkerWrite> g_ThreadPool;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<int, ValidateNoWorkerWrite> NoMTDependencies;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> WorkerThreadCount;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;

void FinalizeWorkerThreadCount();
int BuildInitialWorklist();
void WorkerThreadMain(ThreadPool::Thread *thread);
template <class T> T *HeapAllocate();
void GenerateCodeGenSummary(const TimingMap &timings, __int64 elapsed);
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER *);

// @ 0x100f30f0 forced 0,1,3,4,5,2,6,7,8; conv ?Drain@?$WorkQueueBase@PAUtagSYMBOL@@@@QAEXK@Z dead=1; conv ?CreateWorkers@ThreadPool@@QAEXP6IXPAUThread@1@@ZI@Z dead=1; conv ?WaitForWorkers@ThreadPool@@QAEXK@Z dead=1; conv ?_Freeheadnode@?$_Tree_alloc@$0A@U?$_Tree_base_types@U?$pair@QAUtagSYMBOL@@U?$pair@T_LARGE_INTEGER@@T1@@std@@@std@@V?$UTCPoolAllocator@$0DA@U?$pair@PAUtagSYMBOL@@U?$pair@T_LARGE_INTEGER@@T1@@std@@@std@@@@@std@@@std@@QAEXPAU?$_Tree_node@U?$pair@QAUtagSYMBOL@@U?$pair@T_LARGE_INTEGER@@T1@@std@@@std@@PAX@2@@Z dead=0; counts entry=1000 fill; speed off
void DoMultithreadedCompilation()
{
    WorkQueue queue;
    g_WorkQueue.value = &queue;
    _LARGE_INTEGER start;
    QueryPerformanceCounter(&start);
    FinalizeWorkerThreadCount();
    MTDependencyGraph graph(Eentry_list.value, NoMTDependencies.value != 0, CGnodes.value != 0);
    g_MTDependencyGraph.value = &graph;
    graph.Schedule();
    if (BuildInitialWorklist() > 0 || graph.hasInitializers) {
        if (!g_ThreadPool.value)
            g_ThreadPool.value = HeapAllocate<ThreadPool>();
        MEMALLO::ReserveMemoryAllocatorSlots(WorkerThreadCount.value);
        g_ThreadPool.value->CreateWorkers(WorkerThreadMain, WorkerThreadCount.value);
        queue.Start();
        queue.Drain(0xffffffff);
        if (graph.MarkFirstInitializerReady())
            queue.Drain(0xffffffff);
        queue.Stop();
        g_ThreadPool.value->WaitForWorkers(0xffffffff);
    }
    _LARGE_INTEGER end;
    QueryPerformanceCounter(&end);
    GenerateCodeGenSummary(g_WorkQueue.value->timings, end.QuadPart - start.QuadPart);
    g_WorkQueue.value = 0;
    g_MTDependencyGraph.value = 0;
}
