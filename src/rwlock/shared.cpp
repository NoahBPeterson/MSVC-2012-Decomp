#include "rwlock.h"
extern "C" long _InterlockedIncrement(volatile long *n);
#pragma intrinsic(_InterlockedIncrement)
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(void **lock);

// Takes the lock for reading. The thread that holds it for writing only counts.
// @ 0x1011b030 forced 0,3,4,1,2
void rwlock::AcquireShared()
{
    unsigned long thread = GetCurrentThreadId();
    if (count < 0 && owner == thread) {
        count--;
    } else {
        AcquireSRWLockShared(&lock);
        _InterlockedIncrement(&count);
    }
}
