// Library vector move assignment from dbg.obj, as the compiler's own <vector> has it: the allocator is compared twice,
// the first time for a propagation that its traits rule out. _Tidy and _Assign_rv are kept out of line by hand: the
// original link did not inline them.
#include <new>
#include <utility>
#include <vector>

char *getmem(unsigned pool, unsigned size);         // 0x10128440, memallo.obj

// The allocator of pool.h with a destructor: the zeroed local of the original is the compiler's record of which
// allocator temporaries exist, and it keeps one only for a type with a destructor.
template <int Pool, class T>
class UTCPoolAllocator {
public:
    typedef T value_type;
    typedef T *pointer;
    typedef const T *const_pointer;
    typedef T &reference;
    typedef const T &const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef UTCPoolAllocator<Pool, U> other; };

    UTCPoolAllocator() {}
    ~UTCPoolAllocator() {}
    template <class U> UTCPoolAllocator(const UTCPoolAllocator<Pool, U> &) {}
    pointer allocate(size_type n) const { return (pointer)getmem(Pool, n * sizeof(T)); }
    pointer allocate(size_type n, const void *) const { return (pointer)getmem(Pool, n * sizeof(T)); }
    void deallocate(pointer, size_type) const {}     // a pool is freed as a whole
    size_type max_size() const { return (size_type)-1 / sizeof(T); }
    pointer address(reference r) const { return &r; }
    const_pointer address(const_reference r) const { return &r; }
    void construct(pointer p, const T &v) const { new ((void *)p) T(v); }
    template <class U> void construct(pointer p, U &&v) const { new ((void *)p) T(std::forward<U>(v)); }
    void destroy(pointer p) const { p->~T(); }
};

template <int P, class T, int Q, class U>
inline bool operator==(const UTCPoolAllocator<P, T> &, const UTCPoolAllocator<Q, U> &) { return true; }
template <int P, class T, int Q, class U>
inline bool operator!=(const UTCPoolAllocator<P, T> &, const UTCPoolAllocator<Q, U> &) { return false; }

typedef std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > PoolVector;

template <> __declspec(noinline) void PoolVector::_Tidy();
template <> __declspec(noinline) void PoolVector::_Assign_rv(PoolVector &&);

// @ 0x101be6c0 forced inline ??$?9V?$UTCPoolAllocator@$03K@@V0@@std@@YI_NABU?$_Wrap_alloc@V?$UTCPoolAllocator@$03K@@@0@0@Z#2 no; conv ??$?9V?$UTCPoolAllocator@$03K@@V0@@std@@YI_NABU?$_Wrap_alloc@V?$UTCPoolAllocator@$03K@@@0@0@Z dead=0,1
template PoolVector &PoolVector::operator=(PoolVector &&);
