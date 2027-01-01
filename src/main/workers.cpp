// build: /EHs-c-
#include "func.h"
#include "workers.h"
#include <new>
#include <stdlib.h>

class rwlock {};

template<class T>
void HeapDelete(T *p)
{
    if (p) {
        p->~T();
        free(p);
    }
}

// @ 0x100fb5d0 exact
template void HeapDelete<rwlock>(rwlock *);

template<class T>
T *HeapAllocate()
{
    void *p = p2malloc(sizeof(T));
    return p ? new (p) T() : 0;
}

// @ 0x100f23a0 forced frame align pad
template ThreadPool *HeapAllocate<ThreadPool>();

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
struct MEMALLO {
    typedef std::vector<MEMALLO *, UTCPoolAllocator<48, MEMALLO *> > Allocators;
    static AccessControlled<Allocators *, ValidateNoWorkerWrite> allocators;
    static void ReserveMemoryAllocatorSlots(unsigned long);
};

// @ 0x100f29c0 forced frame align pad
void MEMALLO::ReserveMemoryAllocatorSlots(unsigned long workers)
{
    allocators.value->resize(workers + 1);
}

int dop2_Codegen(tagFUNC *);

// @ 0x10095cf0 exact
void ProcessFunction(tagFUNC *func)
{
    if (!func->skipCodegen)
        func->codegenResult = dop2_Codegen(func);
}
