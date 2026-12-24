// @ 0x101bd330 forced conv ??_G?$pair@QAU_iobuf@@V?$basic_stringstream@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$0DA@G@@@std@@@std@@QAEPAXI@Z dead=1; shrinkwrap off
// std::_Tree<...>::erase(const_iterator) for the diagnostic stream map in
// context.obj: map<_iobuf *, basic_stringstream<unsigned short,
// char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> >,
// less<_iobuf *>, UTCPoolAllocator<48, pair<_iobuf *,
// basic_stringstream<...> > > >.
#include <stdlib.h>
#include <sstream>
#include "pool.h"

// "invalid map/set<T> iterator", at its address in the original.
extern const char g_10027804[];
#define _Xout_of_range(x) _Xout_of_range(g_10027804)
#include <map>
#undef _Xout_of_range
#include <set>

// Pool 48 is the ordinary heap in context.obj: what it hands out goes back
// through free.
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

struct _iobuf;

typedef std::basic_stringstream<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> > Stream;

typedef std::map<_iobuf *, Stream, std::less<_iobuf *>,
    UTCPoolAllocator<48, std::pair<_iobuf *, Stream> > > StreamMap;

// The original link folded the tree helpers with those of two other containers: _Min, _Max and
// _Rrotate carry the names of set<unsigned long>, _Lrotate that of map<unsigned int, long>.
typedef std::_Tree<std::_Tset_traits<unsigned long, std::less<unsigned long>,
    UTCPoolAllocator<4, unsigned long>, false> > KeySetTree;
typedef std::_Tree<std::_Tmap_traits<unsigned int, long, std::less<unsigned int>,
    UTCPoolAllocator<8, std::pair<unsigned int, long> >, false> > IndexMapTree;
struct KeySetAccess : KeySetTree {
    void RotateRight(_Nodeptr node) { _Rrotate(node); }
};
struct IndexMapAccess : IndexMapTree {
    void RotateLeft(_Nodeptr node) { _Lrotate(node); }
};

typedef std::_Tree<std::_Tmap_traits<_iobuf *, Stream, std::less<_iobuf *>,
    UTCPoolAllocator<48, std::pair<_iobuf *, Stream> >, false> > StreamTree;
typedef std::_Tree_val<std::_Tree_simple_types<std::pair<_iobuf *const, Stream> > > StreamTreeVal;
typedef std::_Tree_val<std::_Tree_simple_types<unsigned long> > KeySetVal;

namespace std {
template <> __declspec(noinline) KeySetVal::_Nodeptr KeySetVal::_Min(_Nodeptr node)
{
    while (!_Isnil(_Left(node)))
        node = _Left(node);
    return node;
}
template <> __declspec(noinline) KeySetVal::_Nodeptr KeySetVal::_Max(_Nodeptr node)
{
    while (!_Isnil(_Right(node)))
        node = _Right(node);
    return node;
}
template <> __forceinline StreamTreeVal::_Nodeptr StreamTreeVal::_Min(_Nodeptr node)
{
    return (_Nodeptr)KeySetVal::_Min((KeySetVal::_Nodeptr)node);
}
template <> __forceinline StreamTreeVal::_Nodeptr StreamTreeVal::_Max(_Nodeptr node)
{
    return (_Nodeptr)KeySetVal::_Max((KeySetVal::_Nodeptr)node);
}
template <> __forceinline void StreamTree::_Lrotate(_Nodeptr node)
{
    ((IndexMapAccess *)this)->RotateLeft((IndexMapAccess::_Nodeptr)node);
}
template <> __forceinline void StreamTree::_Rrotate(_Nodeptr node)
{
    ((KeySetAccess *)this)->RotateRight((KeySetAccess::_Nodeptr)node);
}
}

void subq_101bd330_probe(StreamMap *m, StreamMap::const_iterator it)
{
    m->erase(it);
}
