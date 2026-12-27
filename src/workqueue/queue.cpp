// build: ltcg /EHs-c- /Ob1
#include "workers.h"

struct tagSYMBOL;
struct _RTL_CRITICAL_SECTION { char field_0[24]; };
extern "C" {
__declspec(dllimport) void __stdcall InitializeCriticalSection(_RTL_CRITICAL_SECTION *);
__declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION *);
__declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION *);
__declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION *);
__declspec(dllimport) void *__stdcall CreateEventW(void *, int, int, const wchar_t *);
__declspec(dllimport) int __stdcall SetEvent(void *);
__declspec(dllimport) int __stdcall CloseHandle(void *);
__declspec(dllimport) unsigned long __stdcall GetTickCount();
__declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *, unsigned long);
__declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void *, unsigned long, int);
}

// Both wait paths in this build use an infinite timeout.
const unsigned long infinite = 0xffffffff;
const unsigned long waitIoCompletion = 0xc0;

// @ 0x100f2ba0 exact
unsigned long AlertableWaitForSingleObject(void *event, unsigned long)
{
    GetTickCount();
    unsigned long status;
    do {
        status = WaitForSingleObjectEx(event, infinite, 1);
    } while (status == waitIoCompletion);
    return status;
}

class WorkQueueEvent {
    void *event;
public:
    WorkQueueEvent();
    ~WorkQueueEvent() { CloseHandle(event); }
    void Signal() { SetEvent(event); }
    void Listen(_RTL_CRITICAL_SECTION *, unsigned long);
};

// @ 0x100f2f20 exact
WorkQueueEvent::WorkQueueEvent() : event(CreateEventW(0, 0, 0, 0))
{
}

// @ 0x101a96f0 exact
void WorkQueueEvent::Listen(_RTL_CRITICAL_SECTION *lock, unsigned long)
{
    LeaveCriticalSection(lock);
    if (WaitForSingleObject(event, infinite))
        HardTerminate();
    EnterCriticalSection(lock);
}

// Only the deque's size and the lifetime of its proxy are visible here.
namespace std {
struct _Container_base12 {
    void *proxy;
    __declspec(dllimport) ~_Container_base12();
};
template<class T> struct _Deque_simple_types;
template<class Types> class _Deque_val : public _Container_base12 {
public:
    _Deque_val();
    void *map;
    unsigned mapSize, first, count;
};
template<class T, class Alloc> struct _Deque_base_types;
template<bool, class Types> class _Deque_alloc;
template<class T, class Alloc>
class _Deque_alloc<false, _Deque_base_types<T, Alloc> >
    : public _Deque_val<_Deque_simple_types<T> > {
public:
    void _Alloc_proxy();
    void _Free_proxy();
    _Deque_alloc() { _Alloc_proxy(); }
    __forceinline ~_Deque_alloc() { _Free_proxy(); }
};
template<class T, class Alloc>
class deque : public _Deque_alloc<false, _Deque_base_types<T, Alloc> > {
protected:
    void _Tidy();
public:
    __forceinline ~deque() { _Tidy(); }
    void push_back(const T &);
    bool empty() const { return count == 0; }
};
}

template<class T> class WorkQueueBase {
    std::deque<T, UTCPoolAllocator<48, T> > pending;
    _RTL_CRITICAL_SECTION lock;
    WorkQueueEvent available;
    void *drained;
    int waiting, active;
    bool started, stopping;
    virtual void StartTiming(T);         // nothing here: WorkQueue measures
    virtual void EndTiming(T);
    // Enqueue inlines the wake-up test; Start and Stop tail-call it.
    __forceinline void SignalIfWaiting() {
        if (started && waiting > 0)
            available.Signal();
    }
    void WakeConsumer();
public:
    WorkQueueBase();
    ~WorkQueueBase();
    void Start();
    void Stop();
    void Enqueue(T);
    void MarkWorkCompleted(T);
    void Drain(unsigned long);
};

template<class T>
WorkQueueBase<T>::WorkQueueBase()
    : waiting(0), active(0), started(false), stopping(false)
{
    InitializeCriticalSection(&lock);
    drained = CreateEventW(0, 0, 0, 0);
}

template<class T>
WorkQueueBase<T>::~WorkQueueBase()
{
    DeleteCriticalSection(&lock);
    CloseHandle(drained);
}

template<class T>
void WorkQueueBase<T>::WakeConsumer()
{
    SignalIfWaiting();
}

template<class T>
void WorkQueueBase<T>::Start()
{
    EnterCriticalSection(&lock);
    started = true;
    if (pending.empty())
        SetEvent(drained);
    LeaveCriticalSection(&lock);
    WakeConsumer();
}

template<class T>
void WorkQueueBase<T>::Stop()
{
    EnterCriticalSection(&lock);
    stopping = true;
    LeaveCriticalSection(&lock);
    WakeConsumer();
}

template<class T>
void WorkQueueBase<T>::Enqueue(T item)
{
    EnterCriticalSection(&lock);
    pending.push_back(item);
    LeaveCriticalSection(&lock);
    SignalIfWaiting();
}

template<class T>
void WorkQueueBase<T>::MarkWorkCompleted(T item)
{
    EnterCriticalSection(&lock);
    EndTiming(item);
    if (!--active && pending.empty())
        SetEvent(drained);
    LeaveCriticalSection(&lock);
}

template<class T>
void WorkQueueBase<T>::Drain(unsigned long timeout)
{
    if (AlertableWaitForSingleObject(drained, timeout))
        HardTerminate();
}

// The linker keeps one empty function with these parameters, enop_ul_psym_us.
template<class T> void WorkQueueBase<T>::StartTiming(T) {}
template<class T> void WorkQueueBase<T>::EndTiming(T) {}
template void WorkQueueBase<tagSYMBOL *>::StartTiming(tagSYMBOL *);
template void WorkQueueBase<tagSYMBOL *>::EndTiming(tagSYMBOL *);

// @ 0x100f2ed0 exact
template WorkQueueBase<tagSYMBOL *>::WorkQueueBase();
// @ 0x100f3230 exact
template WorkQueueBase<tagSYMBOL *>::~WorkQueueBase();
// @ 0x100f2ae0 exact
template void WorkQueueBase<tagSYMBOL *>::WakeConsumer();
// @ 0x100f2b00 forced 0,2,1
template void WorkQueueBase<tagSYMBOL *>::Start();
// @ 0x100f2b40 exact
template void WorkQueueBase<tagSYMBOL *>::Stop();
// @ 0x10095d40 forced 0,1,3,2
template void WorkQueueBase<tagSYMBOL *>::Enqueue(tagSYMBOL *);
// @ 0x10095e20 forced 0,3,1,2
template void WorkQueueBase<tagSYMBOL *>::MarkWorkCompleted(tagSYMBOL *);
// @ 0x100f2bc0 exact
template void WorkQueueBase<tagSYMBOL *>::Drain(unsigned long);
