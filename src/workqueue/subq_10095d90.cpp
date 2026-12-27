// std::deque<tagSYMBOL *, UTCPoolAllocator<48, tagSYMBOL *> >::push_back from workqueue.obj.
// build: ltcg
// The original's containers told their base class that iterators are out of date, which these headers do only for debugging.
// The rest of the program is not made for debugging, so its library has nothing to report an error with.
#define _DEBUG 1
#define _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH
#define _ALLOW_RUNTIME_LIBRARY_MISMATCH
#pragma comment(linker, "/alternatename:__imp_?_Debug_message@std@@YAXPB_W0I@Z=__imp__abort")
#include <deque>

struct tagSYMBOL;

// The pool allocator here gets its memory from p2malloc, not from a pool (the original calls it directly).
void *p2malloc(unsigned);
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
    pointer allocate(size_type n) const { return (pointer)p2malloc(n * sizeof(T)); }
    pointer allocate(size_type n, const void *) const { return (pointer)p2malloc(n * sizeof(T)); }
    void deallocate(pointer, size_type) const {}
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

// @ 0x10095d90 forced 0,3,5,6,7,1,2,4
template void std::deque<tagSYMBOL *, UTCPoolAllocator<48, tagSYMBOL *> >::push_back(tagSYMBOL *const &);
