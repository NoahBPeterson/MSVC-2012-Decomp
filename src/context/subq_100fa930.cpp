// Erase of a subtree of the thread context's stream map, from context.obj.
#include <map>
#include <sstream>
#include <utility>
#include <cstdlib>
#include "pool.h"

struct _iobuf;

// Pool 48 is the ordinary heap: what it hands out goes back through free.
template<class T> class UTCPoolAllocator<48, T> {
public:
    typedef T value_type;
    typedef T *pointer;
    typedef const T *const_pointer;
    typedef T &reference;
    typedef const T &const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template<class U> struct rebind { typedef UTCPoolAllocator<48, U> other; };
    UTCPoolAllocator() {}
    template<class U> UTCPoolAllocator(const UTCPoolAllocator<48, U> &) {}
    pointer allocate(size_type n) const { return (pointer)malloc(n * sizeof(T)); }
    pointer allocate(size_type n, const void *) const { return (pointer)malloc(n * sizeof(T)); }
    void deallocate(pointer p, size_type) const { free(p); }
    size_type max_size() const { return (size_type)-1 / sizeof(T); }
    pointer address(reference r) const { return &r; }
    const_pointer address(const_reference r) const { return &r; }
    template<class U> void construct(pointer p, U &&v) const { new ((void *)p) T(std::forward<U>(v)); }
    template<class U> void destroy(U *p) const { p->~U(); }
};

typedef std::basic_stringstream<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> > Stream;

// @ 0x100fa930 forced 0,2/1; conv ??_G?$pair@QAU_iobuf@@V?$basic_stringstream@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$0DA@G@@@std@@@std@@QAEPAXI@Z dead=1
typedef std::_Tree<std::_Tmap_traits<_iobuf *, Stream, std::less<_iobuf *>, UTCPoolAllocator<48, std::pair<_iobuf *, Stream> >, false> > StreamTree;
template void StreamTree::_Erase(std::_Tree_node<std::pair<_iobuf * const, Stream>, void *> *);
