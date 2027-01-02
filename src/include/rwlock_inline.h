// The functions of rwlock for the callers that the original expands them in.
#pragma once

#include "rwlock.h"

extern "C" {
long _InterlockedIncrement(volatile long *);
long _InterlockedDecrement(volatile long *);
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
__declspec(dllimport) void __stdcall AcquireSRWLockShared(void **);
__declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void **);
__declspec(dllimport) void __stdcall ReleaseSRWLockShared(void **);
__declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void **);
}
#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

__forceinline void rwlock::AcquireSharedInline()
{
    unsigned long thread = GetCurrentThreadId();
    if (count < 0 && owner == thread)
        --count;
    else {
        AcquireSRWLockShared(&lock);
        _InterlockedIncrement(&count);
    }
}

__forceinline void rwlock::AcquireExclusiveInline()
{
    unsigned long thread = GetCurrentThreadId();
    if (owner != thread) {
        AcquireSRWLockExclusive(&lock);
        owner = thread;
    }
    --count;
}

__forceinline void rwlock::ReleaseInline()
{
    if (count > 0) {
        _InterlockedDecrement(&count);
        ReleaseSRWLockShared(&lock);
    } else if (++count == 0) {
        owner = 0;
        ReleaseSRWLockExclusive(&lock);
    }
}
