// build: /O2
// Global initialisers of memallo.obj. The functions have no public names, so they carry their addresses.
struct MEMALLO;
class ValidateNoWorkerWrite;
class NoValidation;
template<class T, class V> class AccessControlled {
public:
    T value;
};
namespace std { template<class T, class A> class vector; }
template<unsigned Pool, class T> class UTCPoolAllocator;

// The system's list head: the first entry, then the depth and a sequence number.
union _SLIST_HEADER {
    unsigned __int64 Alignment;
};

struct MEMALLO {
    static AccessControlled<_SLIST_HEADER, NoValidation> FreedPools;
    static AccessControlled<std::vector<MEMALLO *, UTCPoolAllocator<48, MEMALLO *> > *, ValidateNoWorkerWrite> allocators;
};

// @ 0x102953f0 exact
void sub_102953f0()
{
    MEMALLO::FreedPools.value = _SLIST_HEADER();
}

// @ 0x10295400 exact
void sub_10295400()
{
    MEMALLO::allocators.value = 0;
}
