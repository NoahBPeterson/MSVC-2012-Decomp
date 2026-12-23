// _Tree_alloc::_Buyheadnode for the two pool-48 maps of context.obj.
// The allocator's allocate calls p2malloc here (getmem is not inlined in this object), so it is
// rebuilt locally; its name is what the function's public name says.
#include <map>
#include <sstream>
#include <utility>

void *p2malloc(unsigned);

template<int Pool, class T>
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

struct tagMOD;
struct _iobuf;
class WARNING_TABLE { public: int data[631]; };

typedef std::basic_stringstream<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> > DiagnosticStream;

// @ 0x100fa880 exact
// @ 0x100fa990 exact
template class std::_Tree_alloc<false, std::_Tree_base_types<std::pair<_iobuf *const, DiagnosticStream>,
    UTCPoolAllocator<48, std::pair<_iobuf *, DiagnosticStream> > > >;
template class std::_Tree_alloc<false, std::_Tree_base_types<std::pair<tagMOD *const, WARNING_TABLE>,
    UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> > > >;
