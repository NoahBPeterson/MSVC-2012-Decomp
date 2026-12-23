// Tree erase from main.obj (std::_Tree members of the symbol timing map).
#include "pool.h"
#include <map>
#include <utility>
#include <cstdlib>

struct tagSYMBOL;
union _LARGE_INTEGER { struct { unsigned LowPart; long HighPart; } u; long long QuadPart; };
typedef tagSYMBOL *SymPtr;
typedef std::pair<SymPtr, std::pair<_LARGE_INTEGER, _LARGE_INTEGER> > TimingEntry;
typedef std::_Tree_node<std::pair<SymPtr const, std::pair<_LARGE_INTEGER, _LARGE_INTEGER> >, void *> TimingNode;

// The original gives each tree node back to the C heap (its _Erase calls free), so the pool
// allocator's deallocate for this node does too.
template <> class UTCPoolAllocator<48, TimingNode> {
public:
    typedef TimingNode value_type;
    typedef TimingNode *pointer;
    typedef const TimingNode *const_pointer;
    typedef TimingNode &reference;
    typedef const TimingNode &const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef UTCPoolAllocator<48, U> other; };

    UTCPoolAllocator() {}
    template <class U> UTCPoolAllocator(const UTCPoolAllocator<48, U> &) {}
    pointer allocate(size_type n) const { return (pointer)getmem(48, n * sizeof(TimingNode)); }
    pointer allocate(size_type n, const void *) const { return (pointer)getmem(48, n * sizeof(TimingNode)); }
    void deallocate(pointer p, size_type) const { free(p); }
    size_type max_size() const { return (size_type)-1 / sizeof(TimingNode); }
    pointer address(reference r) const { return &r; }
    const_pointer address(const_reference r) const { return &r; }
    void construct(pointer p, const TimingNode &v) const { new ((void *)p) TimingNode(v); }
    template <class U> void construct(pointer p, U &&v) const { new ((void *)p) TimingNode(std::forward<U>(v)); }
    void destroy(pointer p) const { p->~TimingNode(); }
};

// @ 0x10096060 exact
template class std::_Tree<std::_Tmap_traits<SymPtr, std::pair<_LARGE_INTEGER, _LARGE_INTEGER>, std::less<SymPtr>,
                                            UTCPoolAllocator<48, TimingEntry>, false> >;
