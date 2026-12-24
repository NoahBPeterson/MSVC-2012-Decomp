// build: ltcg /EHs-c-
// Allocate<0, std::map<unsigned, unsigned, ...>>: pool allocation of a map of numbers in p2dpc.obj.
#include <map>
#include <new>

char *__fastcall getmem(unsigned pool, unsigned size);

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
    template <class U> UTCPoolAllocator(const UTCPoolAllocator<Pool, U> &) {}
    pointer allocate(size_type n) const { return (pointer)getmem(Pool, n * sizeof(T)); }
    pointer allocate(size_type n, const void *) const { return (pointer)getmem(Pool, n * sizeof(T)); }
    void deallocate(pointer, size_type) const {}
    size_type max_size() const { return (size_type)-1 / sizeof(T); }
    pointer address(reference r) const { return &r; }
    const_pointer address(const_reference r) const { return &r; }
    void construct(pointer p, const T &v) const { new ((void *)p) T(v); }
    template <class U> void construct(pointer p, U &&v) const { new ((void *)p) T(std::forward<U>(v)); }
    void destroy(pointer p) const { p->~T(); }
};

typedef std::map<unsigned int, unsigned int, std::less<unsigned int>,
    UTCPoolAllocator<0, std::pair<unsigned int, unsigned int> > > NumberMap;

template <int Pool, class T>
T *__fastcall Allocate()
{
    T *p = (T *)getmem(Pool, sizeof(T));
    return p ? new (p) T : 0;
}

// Inline the outer layers of map's constructor, but keep the tree allocator's call.
// @ 0x10226870 exact
#pragma inline_depth(4)
template NumberMap *__fastcall Allocate<0, NumberMap>();
