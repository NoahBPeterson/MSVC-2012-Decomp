// build: /GS
#include "worker_lifetime.h"
#include <excpt.h>
#include "interlockedcounter.h"

extern "C" {
__declspec(dllimport) int __stdcall SetEvent(void *);
__declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *, unsigned long);
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
}
extern InterlockedCounter<long> Nerrors;
__declspec(noreturn) void HardTerminate();
void WorkerThreadMain(ThreadPool::Thread *);

// The filter does not read its Thread argument (0x101e72a0), and the original passes whatever is in ecx.
// @ 0x101aa700 forced 0,1,3,2/4,5,6,7,8; conv ?ExceptionFilter@ThreadPool@@AAEHABUThread@1@PAU_EXCEPTION_POINTERS@@@Z dead=1
unsigned ThreadPool::Thread::Main()
{
    __try {
        for (;;) {
            if (WaitForSingleObject(ready, ~0ul))
                HardTerminate();
            work(this);
            SetEvent(finished);
        }
    } __except (owner->ExceptionFilter(*this, GetExceptionInformation())) {
        if (GetCurrentThreadId() == (unsigned long)owner->exceptionThread)
            exit(Nerrors.value);
        return Nerrors.value;
    }
}

// @ 0x100f2a30 forced 0,2,6,3,4,5,7,1; frame align pad; reg requested edi; reg p esi
void ThreadPool::CreateWorkers(void (__fastcall *)(Thread *), unsigned requested)
{
    if (requested >= 64)
        requested = 63;
    SetThreadCount(requested);
    typedef std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<Thread *> > > Iterator;
    Iterator end = { threads.last };
    for (Thread **p = threads.first; ; ++p) {
        Iterator it = { p };
        if (!(it != end))
            break;
        Thread *thread = *p;
        if (thread->index < requested) {
            thread->work = WorkerThreadMain;
            SetEvent(thread->ready);
        }
    }
}
