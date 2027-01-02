// A lock that many threads may hold to read and one to write. The writer may take it again.
#pragma once

class rwlock {
    void *lock;                            // 0x0: an SRWLOCK
    long count;                            // 0x4: the readers, or minus the times the writer holds it
    unsigned long owner;                   // 0x8: the writer's thread
public:
    void AcquireShared();
    void AcquireExclusive();
    void Release();

    // The same three, for the places where the original has them expanded: rwlock_inline.h.
    __forceinline void AcquireSharedInline();
    __forceinline void AcquireExclusiveInline();
    __forceinline void ReleaseInline();
};
