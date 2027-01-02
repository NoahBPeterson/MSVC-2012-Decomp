// The thread pool's exception filter.
#include <intrin.h>
#include "accesscontrolled.h"

struct EXCEPTION_RECORD { int ExceptionCode; };
struct _EXCEPTION_POINTERS { EXCEPTION_RECORD *ExceptionRecord; void *ContextRecord; };

template<class T> class InterlockedCounter { public: volatile T value; };

extern volatile long AbortInProgress;
extern AccessControlled<int, ValidateNoWorkerWrite> DontTrapExceptions;
extern InterlockedCounter<long> Nerrors;
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
long __cdecl StackExtendingFilter(_EXCEPTION_POINTERS *, long (__cdecl *)(_EXCEPTION_POINTERS *));
long __cdecl error_reporting_filter_core(_EXCEPTION_POINTERS *);

class ThreadPool {
    struct Thread { int field_0; };
    int ExceptionFilter(const Thread &, _EXCEPTION_POINTERS *);
};

// @ 0x101e72a0 exact
int ThreadPool::ExceptionFilter(const Thread &, _EXCEPTION_POINTERS *ep)
{
    int code = ep->ExceptionRecord->ExceptionCode;
    if (AbortInProgress && code == 0xe06d5032)
        return 1;
    if (code == 0x80000003 || code == 0xe06d5032 || DontTrapExceptions.value)
        return 0;
    unsigned long tid = GetCurrentThreadId();
    if (_InterlockedCompareExchange((volatile long *)this, (long)tid, 0) != 0)
        return 1;
    _InterlockedIncrement(&Nerrors.value);
    return StackExtendingFilter(ep, error_reporting_filter_core);
}
