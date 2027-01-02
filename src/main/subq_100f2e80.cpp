// @ 0x100f2e80 exact
// std::_Tree<std::_Tmap_traits<...>>::clear from main.obj.
// The std pieces are declared here by hand so that _Erase stays an
// out-of-line call, as in the original.
#include "pool.h"
#include <utility>
#include "largeinteger.h"

struct tagSYMBOL;

namespace std {

template<class _Ty> struct less;

template<class _Kty, class _Ty, class _Pr, class _Alloc, bool _Mfl>
class _Tmap_traits
{
public:
    typedef _Kty key_type;
    typedef _Ty mapped_type;
    typedef pair<const _Kty, _Ty> value_type;
    typedef _Pr key_compare;
    typedef _Alloc allocator_type;
};

template<class _Val, class _Void>
struct _Tree_node
{
    _Tree_node *_Left;
    _Tree_node *_Parent;
    _Tree_node *_Right;
    char _Color;
    char _Isnil;
    _Val _Myval;
};

template<class _Traits>
class _Tree
{
public:
    typedef typename _Traits::value_type value_type;
    typedef _Tree_node<value_type, void *> _Node;
    typedef _Node *_Nodeptr;

    void clear();

protected:
    void _Erase(_Nodeptr _Rootnode);

    _Nodeptr _Myhead;
    unsigned int _Mysize;
};

template<class _Traits>
void _Tree<_Traits>::clear()
{
    _Erase(_Myhead->_Parent);
    _Myhead->_Parent = _Myhead;
    _Myhead->_Left = _Myhead;
    _Myhead->_Right = _Myhead;
    _Mysize = 0;
}

} // namespace std

typedef std::pair<_LARGE_INTEGER, _LARGE_INTEGER> Timing;
typedef std::_Tmap_traits<tagSYMBOL *, Timing, std::less<tagSYMBOL *>,
    UTCPoolAllocator<48, std::pair<tagSYMBOL *, Timing> >, false> TimingTraits;

template void std::_Tree<TimingTraits>::clear();
