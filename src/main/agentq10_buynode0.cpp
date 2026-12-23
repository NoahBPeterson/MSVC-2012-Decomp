// Library tree member from main.obj.
#include <map>
#include <utility>

struct tagSYMBOL;
union _LARGE_INTEGER { struct { unsigned LowPart; long HighPart; } u; long long QuadPart; };
typedef tagSYMBOL *SymPtr;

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

// @ 0x100960a0 open 92% frame: 4 bytes of stack padding; the original keeps the stack 8-aligned before the p2malloc call
template class std::map<SymPtr, std::pair<_LARGE_INTEGER, _LARGE_INTEGER>, std::less<SymPtr>,
    UTCPoolAllocator<48, std::pair<SymPtr, std::pair<_LARGE_INTEGER, _LARGE_INTEGER> > > >;
