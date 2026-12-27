// build: /O2
// Global initialisers of memallo.obj. The functions have no public names, so they carry their addresses.
#include "startup.h"

struct MEMALLO;
namespace std { template<class T, class A> class vector; }
template<unsigned Pool, class T> class UTCPoolAllocator;

// The system's list head: the first entry, then the depth and a sequence number.
union _SLIST_HEADER {
    unsigned __int64 Alignment;
};

template <> __forceinline AccessControlled<_SLIST_HEADER, NoValidation>::AccessControlled()
{
    value = _SLIST_HEADER();
}

struct MEMALLO {
    static AccessControlled<_SLIST_HEADER, NoValidation> FreedPools;
    static AccessControlled<std::vector<MEMALLO *, UTCPoolAllocator<48, MEMALLO *> > *, ValidateNoWorkerWrite> allocators;
};

// @ 0x102953f0 exact
AccessControlled<_SLIST_HEADER, NoValidation> MEMALLO::FreedPools;

// @ 0x10295400 exact
AccessControlled<std::vector<MEMALLO *, UTCPoolAllocator<48, MEMALLO *> > *, ValidateNoWorkerWrite> MEMALLO::allocators;
