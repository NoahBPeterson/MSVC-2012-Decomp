// build: ltcg /Ob1 /EHs-c-
#include "workers.h"
#include <malloc.h>

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<ThreadPool *, ValidateNoWorkerWrite> g_ThreadPool;
template<class T> void HeapDelete(T *);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
unsigned long AlertableWaitForMultipleObjects(unsigned long, void *const *, int, unsigned long);

// The linked wait uses an infinite timeout. CloseThreads does not read its argument.
void ThreadPool::CloseThreads(unsigned long)
{
    if (!count)
        return;
    for (Thread **p = threads.first; p != threads.last; ++p) {
        (*p)->work = Thread::Close;
        SetEvent((*p)->ready);
    }
    void **handles = (void **)_alloca(count * sizeof(void *));
    for (unsigned i = 0; i < count; ++i)
        handles[i] = threads.first[i]->handle;
    if (AlertableWaitForMultipleObjects(count, handles, 1, ~0ul))
        HardTerminate();
    for (Thread **p = threads.first; p != threads.last; ++p)
        HeapDelete(*p);
    threads.last = threads.first;
    count = 0;
}

// @ 0x100f2370 exact
void DestroyThreadPool()
{
    if (g_ThreadPool.value) {
        g_ThreadPool.value->CloseThreads(~0ul);
        HeapDelete(g_ThreadPool.value);
        g_ThreadPool.value = 0;
    }
}

struct tagSYMBOL;
template<int Pool, class T> class UTCPoolAllocator {};
union _LARGE_INTEGER;
template<class T> class WorkQueueBase {
    char field_4[0x40];
    virtual void StartTiming(T);
    virtual void EndTiming(T);
public:
    WorkQueueBase();
    ~WorkQueueBase();
};
namespace std {
template<class K, class V> struct pair;
template<class T, class A> struct _Tree_base_types;
template<class T, class P> struct _Tree_node;
template<bool, class Types> class _Tree_alloc;
template<class T, class A> class _Tree_alloc<false, _Tree_base_types<T, A> > {
    _Tree_node<T, void *> *head;
    unsigned size;
public:
    _Tree_node<T, void *> *_Buyheadnode();
    _Tree_alloc(const A &);
};
template<class T, class A>
_Tree_alloc<false, _Tree_base_types<T, A> >::_Tree_alloc(const A &)
    : head(0), size(0)
{
    head = _Buyheadnode();
}
}
typedef std::pair<_LARGE_INTEGER, _LARGE_INTEGER> Timing;
typedef UTCPoolAllocator<48, std::pair<tagSYMBOL *, Timing> > TimingAllocator;
typedef std::_Tree_base_types<std::pair<tagSYMBOL *const, Timing>, TimingAllocator> TimingTypes;
class WorkQueue : public WorkQueueBase<tagSYMBOL *> {
    std::_Tree_alloc<false, TimingTypes> timings;
    virtual void StartTiming(tagSYMBOL *);
    virtual void EndTiming(tagSYMBOL *);
public:
    WorkQueue();
};

// @ 0x100f2eb0 exact
WorkQueue::WorkQueue() : timings(TimingAllocator()) {}
