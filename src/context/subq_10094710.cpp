// @ 0x10094710 forced 0,2,1~
// std::_Tree::_Erase for the module warning table (context.obj).
#include "pool.h"
#include <map>
#include <utility>
#include <cstdlib>
#include "warningtable.h"

struct tagMOD;

typedef std::pair<tagMOD *, WARNING_TABLE> ModWarning;
typedef std::_Tree_node<std::pair<tagMOD * const, WARNING_TABLE>, void *> WarningNode;

// The original gives each tree node back to the C heap (its _Erase calls free), so the pool
// allocator's deallocate for this node does too.
template <> class UTCPoolAllocator<48, WarningNode> {
public:
    typedef WarningNode value_type;
    typedef WarningNode *pointer;
    typedef const WarningNode *const_pointer;
    typedef WarningNode &reference;
    typedef const WarningNode &const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef UTCPoolAllocator<48, U> other; };

    UTCPoolAllocator() {}
    template <class U> UTCPoolAllocator(const UTCPoolAllocator<48, U> &) {}
    pointer allocate(size_type n) const { return (pointer)getmem(48, n * sizeof(WarningNode)); }
    pointer allocate(size_type n, const void *) const { return (pointer)getmem(48, n * sizeof(WarningNode)); }
    void deallocate(pointer p, size_type) const { free(p); }
    size_type max_size() const { return (size_type)-1 / sizeof(WarningNode); }
    pointer address(reference r) const { return &r; }
    const_pointer address(const_reference r) const { return &r; }
    void construct(pointer p, const WarningNode &v) const { new ((void *)p) WarningNode(v); }
    template <class U> void construct(pointer p, U &&v) const { new ((void *)p) WarningNode(std::forward<U>(v)); }
    void destroy(pointer p) const { p->~WarningNode(); }
};

template class std::_Tree<std::_Tmap_traits<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
                                            UTCPoolAllocator<48, ModWarning>, false> >;
