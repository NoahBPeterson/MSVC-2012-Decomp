// build: /GS
// Tells every thread of the pool to stop, waits for them and frees them.
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
extern "C" void *__cdecl _alloca(unsigned);
template<int N, class T> class UTCPoolAllocator {};
namespace std {
template<class T> struct _Simple_types {};
template<class T> class _String_val {};
template<class T> class _Vector_val {};
template<class V> class _String_const_iterator {
public:
    void *position;
    bool operator!=(const _String_const_iterator &) const;
};
template<class V> class _Vector_const_iterator {
public:
    void *position;
};
template<class V> class _Vector_iterator : public _Vector_const_iterator<V> {
};
template<class T, class A> class vector {
public:
    typedef _Vector_iterator<_Vector_val<_Simple_types<T> > > iterator;
    typedef _Vector_const_iterator<_Vector_val<_Simple_types<T> > > const_iterator;
    T *first, *last, *limit;
    T *begin() { return first; }
    T *end() { return last; }
    iterator erase(const_iterator, const_iterator);
};
}
__declspec(noreturn) void HardTerminate();
unsigned long AlertableWaitForMultipleObjects(unsigned long, void *const *, int, unsigned long);
template<class T> void HeapDelete(T *);
class ThreadPool {
public:
    struct Thread {
        void *handle;
        int field_4;
        void *wake;
        int field_c;
        void (*call)(Thread *);
        static void Close(Thread *);
    };
private:
    int field_0;
    std::vector<Thread *, UTCPoolAllocator<48, Thread *> > threads;
    unsigned count;
    void CloseThreads(unsigned long);
};
struct ThreadIterator : std::_String_const_iterator<std::_String_val<std::_Simple_types<char> > > {
    ThreadIterator(ThreadPool::Thread **at) { position = at; }
    ThreadPool::Thread **At() const { return (ThreadPool::Thread **)position; }
    void operator++() { position = At() + 1; }
};
struct Stop {
    __forceinline void operator()(ThreadPool::Thread *thread) const
    {
        thread->call = &ThreadPool::Thread::Close;
        SetEvent(thread->wake);
    }
};
struct Free {
    __forceinline void operator()(ThreadPool::Thread *thread) const { HeapDelete(thread); }
};
template<class List, class Function> static __forceinline void ForEach(List &list, const Function &call)
{
    for (ThreadIterator end = list.end(), at = list.begin(); ThreadIterator(at) != end; ++at)
        call(*at.At());
}
// @ 0x100f2880 forced 0,1,3,2,4,5,6,8,10,9,11,12,7; conv ?AlertableWaitForMultipleObjects@@YIKKPBQAXHK@Z dead=2,3; reg _this$1 edi; reg _at$1 esi
void ThreadPool::CloseThreads(unsigned long timeout)
{
    if (count) {
        ForEach(threads, Stop());
        void **handles = (void **)_alloca(count * sizeof(void *));
        for (unsigned i = 0; i < count; i++)
            handles[i] = threads.first[i]->handle;
        if (AlertableWaitForMultipleObjects(count, handles, 1, timeout))
            HardTerminate();
        ForEach(threads, Free());
        std::vector<Thread *, UTCPoolAllocator<48, Thread *> >::const_iterator from, to;
        to.position = threads.end();
        from.position = threads.begin();
        threads.erase(from, to);
        count = 0;
    }
}
