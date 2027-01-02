#include "rwlock.h"
extern "C" long _InterlockedDecrement(volatile long *n);
#pragma intrinsic(_InterlockedDecrement)
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(void **lock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void **lock);

// Gives the lock back: a reader while the count is above 0, otherwise the writer.
// @ 0x10120090 forced 0,1,4,2,3
void rwlock::Release()
{
    if (count > 0) {
        _InterlockedDecrement(&count);
        ReleaseSRWLockShared(&lock);
    } else if (++count == 0) {
        owner = 0;
        ReleaseSRWLockExclusive(&lock);
    }
}
