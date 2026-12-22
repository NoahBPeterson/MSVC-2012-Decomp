// Takes the next item off a work queue, waiting until there is one or the queue is closed.
struct _RTL_CRITICAL_SECTION {
    int field_0[6];
};
extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION *);
__declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION *);
__declspec(dllimport) int __stdcall SetEvent(void *);
}
struct tagSYMBOL;
template<int N, class T> class UTCPoolAllocator {};
namespace std {
struct _Container_base12 {
    void *proxy;
};
struct _Iterator_base12 {
    void *proxy;
    _Iterator_base12 *next;
    _Iterator_base12() : proxy(0), next(0) {}
    void _Adopt(const _Container_base12 *);
};
template<class T> struct _Deque_simple_types {};
template<class T> class _Deque_val {};
template<class T> class _Deque_const_iterator : public _Iterator_base12 {
public:
    unsigned offset;
    __forceinline _Deque_const_iterator(unsigned at, const _Container_base12 *owner) { _Adopt(owner); offset = at; }
    const unsigned &operator*() const;
};
template<class T, class A> class deque : public _Container_base12 {
public:
    void *map;
    unsigned mapSize, offset, size;
    __forceinline T front() { return *(const T *)&*_Deque_const_iterator<_Deque_val<_Deque_simple_types<unsigned> > >(offset, this); }
    void pop_front();
};
}
class WorkQueueEvent {
public:
    void *handle;
    int field_4;
    void Listen(_RTL_CRITICAL_SECTION *, unsigned long);
};
template<class T> class WorkQueueBase {
public:
    virtual void OnDequeue(T);
    std::deque<T, UTCPoolAllocator<48, T> > items;
    _RTL_CRITICAL_SECTION lock;
    WorkQueueEvent event;
    int waiting;
    int taken;
    volatile bool open;
    volatile bool closed;
    T Dequeue();
};
// @ 0x10094750 forced 0,1,2,3,5,6,7,8,9,11,4,10; conv ?Listen@WorkQueueEvent@@QAEXPAU_RTL_CRITICAL_SECTION@@K@Z dead=2
template<class T> T WorkQueueBase<T>::Dequeue()
{
    T item = 0;
    EnterCriticalSection(&lock);
    for (;;) {
        if (open && (closed || items.size != 0))
            break;
        waiting++;
        event.Listen(&lock, 0xffffffff);
        waiting--;
    }
    if (!closed) {
        item = items.front();
        items.pop_front();
        taken++;
        OnDequeue(item);
    }
    if ((closed || items.size != 0) && open && waiting > 0)
        SetEvent(event.handle);
    LeaveCriticalSection(&lock);
    return item;
}
template class WorkQueueBase<tagSYMBOL *>;
