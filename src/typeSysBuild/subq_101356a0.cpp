// build: ltcg
// @ 0x101356a0 forced 0,1,2,4,8,5,6,3/7; lines docs/forced/101356a0.txt
// std::vector<std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<
//     std::pair<unsigned int const, tagRICHTYPE *> > > >,
//     std::_Wrap_alloc<UTCPoolAllocator<35, std::_List_unchecked_iterator<...> > > >::_Insert_n
// from typeSysBuild.obj (the unordered_map<unsigned int, tagRICHTYPE *> bucket vector).
#define _HAS_EXCEPTIONS 0      // no try block in the original's _Insert_n
#include <vector>
#include <list>
#include <utility>
#include <new>

struct tagRICHTYPE;

char *getmem(unsigned pool, unsigned size);

template <int Pool, class T> class UTCPoolAllocator {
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
    void deallocate(pointer, size_type) const {}
    size_type max_size() const { return (size_type)-1 / sizeof(T); }
    void construct(pointer p, const T &v) const { new ((void *)p) T(v); }
    void destroy(pointer p) const { p->~T(); }
};
template <int P, class T, int Q, class U>
inline bool operator==(const UTCPoolAllocator<P, T> &, const UTCPoolAllocator<Q, U> &) { return true; }
template <int P, class T, int Q, class U>
inline bool operator!=(const UTCPoolAllocator<P, T> &, const UTCPoolAllocator<Q, U> &) { return false; }

typedef std::pair<unsigned int const, tagRICHTYPE *> Value;
typedef std::_List_simple_types<Value> SimpleTypes;
typedef std::_List_val<SimpleTypes> ListVal;
typedef std::_List_unchecked_iterator<ListVal> ListIter;
typedef std::_Wrap_alloc<UTCPoolAllocator<35, ListIter> > WrapAlloc;

template class std::vector<ListIter, WrapAlloc>;
