// build: ltcg
// std::_Tree<...>::erase(const_iterator) for the symbol map in main.obj:
// map<tagSYMBOL *, pair<_LARGE_INTEGER, _LARGE_INTEGER>, less<tagSYMBOL *>,
//     UTCPoolAllocator<48, pair<tagSYMBOL *, pair<_LARGE_INTEGER, _LARGE_INTEGER>>>>
// The original link folded identical helper bodies: _Min/_Max carry the unsigned long set's
// name and _Rrotate the warning map's (matched at 0x1019ae30 in src/main/library_tree.cpp).
#include <stdlib.h>
#include <map>
#include <set>
#include "pool.h"

// Pool 48 is the ordinary heap here: what it hands out goes back through free.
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

struct tagSYMBOL;
struct tagMOD;
union _LARGE_INTEGER { struct { unsigned LowPart; long HighPart; } u; long long QuadPart; };
class WARNING_TABLE { public: int first, second; };

// The "invalid map/set<T> iterator" message, at its address in the original.

namespace std {

typedef _Tmap_traits<tagSYMBOL *, pair<_LARGE_INTEGER, _LARGE_INTEGER>, less<tagSYMBOL *>,
    UTCPoolAllocator<48, pair<tagSYMBOL *, pair<_LARGE_INTEGER, _LARGE_INTEGER> > >, false> _Sym_traits;
typedef pair<tagSYMBOL *const, pair<_LARGE_INTEGER, _LARGE_INTEGER> > _Sym_value;
typedef _Tree_node<_Sym_value, void *> _Sym_node;
typedef _Tree_val<_Tree_simple_types<_Sym_value> > _Sym_val;
typedef _Tree<_Sym_traits> _Sym_tree;

typedef _Tmap_traits<tagMOD *, WARNING_TABLE, less<tagMOD *>,
    UTCPoolAllocator<48, pair<tagMOD *, WARNING_TABLE> >, false> _Warn_traits;
typedef _Tree_node<pair<tagMOD *const, WARNING_TABLE>, void *> _Warn_node;
typedef _Tree<_Warn_traits> _Warn_tree;

typedef _Tree_node<unsigned long, void *> _K_node;

// Kept out of line, under the folded names the original's calls use.
template <> __declspec(noinline) _K_node *
    _Tree_val<_Tree_simple_types<unsigned long> >::_Min(_K_node *_Pnode)
{
    while (!_Isnil(_Left(_Pnode)))
        _Pnode = _Left(_Pnode);
    return (_Pnode);
}

template <> __declspec(noinline) _K_node *
    _Tree_val<_Tree_simple_types<unsigned long> >::_Max(_K_node *_Pnode)
{
    while (!_Isnil(_Right(_Pnode)))
        _Pnode = _Right(_Pnode);
    return (_Pnode);
}

// _Rrotate is protected, so the folded warning-map instantiation is reached through a derived
// helper; the call it makes carries that name.
struct _Warn_access : _Warn_tree
{
    static void _RotateRight(_Warn_tree *_Tree_, _Warn_node *_Pnode)
    {
        ((_Warn_access *)_Tree_)->_Rrotate(_Pnode);
    }
};

template <>
_Sym_tree::iterator _Sym_tree::erase(_Sym_tree::const_iterator _Where)
{ // erase element at _Where
    if (this->_Isnil(_Where._Mynode()))
        _Xout_of_range("invalid map/set<T> iterator");
    _Sym_node *_Erasednode = _Where._Mynode(); // node to erase
    ++_Where; // save successor iterator for return

    _Sym_node *_Fixnode; // the node to recolor as needed
    _Sym_node *_Fixnodeparent; // parent of _Fixnode (which may be nil)
    _Sym_node *_Pnode = _Erasednode;

    if (this->_Isnil(this->_Left(_Pnode)))
        _Fixnode = this->_Right(_Pnode); // stitch up right subtree
    else if (this->_Isnil(this->_Right(_Pnode)))
        _Fixnode = this->_Left(_Pnode); // stitch up left subtree
    else
    { // two subtrees, must lift successor node to replace erased
        _Pnode = _Where._Mynode(); // _Pnode is successor node
        _Fixnode = this->_Right(_Pnode); // _Fixnode is only subtree
    }

    if (_Pnode == _Erasednode)
    { // at most one subtree, relink it
        _Fixnodeparent = this->_Parent(_Erasednode);
        if (!this->_Isnil(_Fixnode))
            this->_Parent(_Fixnode) = _Fixnodeparent; // link up

        if (_Root() == _Erasednode)
            _Root() = _Fixnode; // link down from root
        else if (this->_Left(_Fixnodeparent) == _Erasednode)
            this->_Left(_Fixnodeparent) = _Fixnode; // link down to left
        else
            this->_Right(_Fixnodeparent) = _Fixnode; // link down to right

        if (_Lmost() == _Erasednode)
            _Lmost() = this->_Isnil(_Fixnode)
                ? _Fixnodeparent // smallest is parent of erased node
                : (_Sym_node *)_Tree_val<_Tree_simple_types<unsigned long> >::_Min((_K_node *)_Fixnode); // smallest in relinked subtree

        if (_Rmost() == _Erasednode)
            _Rmost() = this->_Isnil(_Fixnode)
                ? _Fixnodeparent // largest is parent of erased node
                : (_Sym_node *)_Tree_val<_Tree_simple_types<unsigned long> >::_Max((_K_node *)_Fixnode); // largest in relinked subtree
    }
    else
    { // erased has two subtrees, _Pnode is successor to erased
        this->_Parent(this->_Left(_Erasednode)) = _Pnode; // link left up
        this->_Left(_Pnode) = this->_Left(_Erasednode); // link successor down

        if (_Pnode == this->_Right(_Erasednode))
            _Fixnodeparent = _Pnode; // successor is next to erased
        else
        { // successor further down, link in place of erased
            _Fixnodeparent = this->_Parent(_Pnode); // parent is successor's
            if (!this->_Isnil(_Fixnode))
                this->_Parent(_Fixnode) = _Fixnodeparent; // link fix up
            this->_Left(_Fixnodeparent) = _Fixnode; // link fix down
            this->_Right(_Pnode) = this->_Right(_Erasednode); // link next down
            this->_Parent(this->_Right(_Erasednode)) = _Pnode; // right up
        }

        if (_Root() == _Erasednode)
            _Root() = _Pnode; // link down from root
        else if (this->_Left(this->_Parent(_Erasednode)) == _Erasednode)
            this->_Left(this->_Parent(_Erasednode)) = _Pnode; // link down to left
        else
            this->_Right(this->_Parent(_Erasednode)) = _Pnode; // link down to right

        this->_Parent(_Pnode) = this->_Parent(_Erasednode); // link successor up
        std::swap(this->_Color(_Pnode), this->_Color(_Erasednode)); // recolor it
    }

    if (this->_Color(_Erasednode) == this->_Black)
    { // erasing black link, must recolor/rebalance tree
        for (; _Fixnode != _Root() && this->_Color(_Fixnode) == this->_Black;
            _Fixnodeparent = this->_Parent(_Fixnode))
            if (_Fixnode == this->_Left(_Fixnodeparent))
            { // fixup left subtree
                _Pnode = this->_Right(_Fixnodeparent);
                if (this->_Color(_Pnode) == this->_Red)
                { // rotate red up from right subtree
                    this->_Color(_Pnode) = this->_Black;
                    this->_Color(_Fixnodeparent) = this->_Red;
                    _Lrotate(_Fixnodeparent);
                    _Pnode = this->_Right(_Fixnodeparent);
                }

                if (this->_Isnil(_Pnode))
                    _Fixnode = _Fixnodeparent; // shouldn't happen
                else if (this->_Color(this->_Left(_Pnode)) == this->_Black
                    && this->_Color(this->_Right(_Pnode)) == this->_Black)
                { // redden right subtree with black children
                    this->_Color(_Pnode) = this->_Red;
                    _Fixnode = _Fixnodeparent;
                }
                else
                { // must rearrange right subtree
                    if (this->_Color(this->_Right(_Pnode)) == this->_Black)
                    { // rotate red up from left sub-subtree
                        this->_Color(this->_Left(_Pnode)) = this->_Black;
                        this->_Color(_Pnode) = this->_Red;
                        _Warn_access::_RotateRight((_Warn_tree *)this, (_Warn_node *)_Pnode);
                        _Pnode = this->_Right(_Fixnodeparent);
                    }

                    this->_Color(_Pnode) = this->_Color(_Fixnodeparent);
                    this->_Color(_Fixnodeparent) = this->_Black;
                    this->_Color(this->_Right(_Pnode)) = this->_Black;
                    _Lrotate(_Fixnodeparent);
                    break; // tree now recolored/rebalanced
                }
            }
            else
            { // fixup right subtree
                _Pnode = this->_Left(_Fixnodeparent);
                if (this->_Color(_Pnode) == this->_Red)
                { // rotate red up from left subtree
                    this->_Color(_Pnode) = this->_Black;
                    this->_Color(_Fixnodeparent) = this->_Red;
                    _Warn_access::_RotateRight((_Warn_tree *)this, (_Warn_node *)_Fixnodeparent);
                    _Pnode = this->_Left(_Fixnodeparent);
                }

                if (this->_Isnil(_Pnode))
                    _Fixnode = _Fixnodeparent; // shouldn't happen
                else if (this->_Color(this->_Right(_Pnode)) == this->_Black
                    && this->_Color(this->_Left(_Pnode)) == this->_Black)
                { // redden left subtree with black children
                    this->_Color(_Pnode) = this->_Red;
                    _Fixnode = _Fixnodeparent;
                }
                else
                { // must rearrange left subtree
                    if (this->_Color(this->_Left(_Pnode)) == this->_Black)
                    { // rotate red up from right sub-subtree
                        this->_Color(this->_Right(_Pnode)) = this->_Black;
                        this->_Color(_Pnode) = this->_Red;
                        _Lrotate(_Pnode);
                        _Pnode = this->_Left(_Fixnodeparent);
                    }

                    this->_Color(_Pnode) = this->_Color(_Fixnodeparent);
                    this->_Color(_Fixnodeparent) = this->_Black;
                    this->_Color(this->_Left(_Pnode)) = this->_Black;
                    _Warn_access::_RotateRight((_Warn_tree *)this, (_Warn_node *)_Fixnodeparent);
                    break; // tree now recolored/rebalanced
                }
            }

        this->_Color(_Fixnode) = this->_Black; // stopping node is black
    }

    free(_Erasednode); // pool 48 is the heap; the pair's destructor is trivial

    if (0 < this->_Mysize)
        --this->_Mysize;

    return (iterator(_Where._Ptr, this)); // return successor iterator
}

} // namespace std

typedef std::pair<tagSYMBOL *, std::pair<_LARGE_INTEGER, _LARGE_INTEGER> > SymPair;
template class std::map<tagSYMBOL *, std::pair<_LARGE_INTEGER, _LARGE_INTEGER>, std::less<tagSYMBOL *>, UTCPoolAllocator<48, SymPair> >;

// @ 0x101d4960 forced shrinkwrap off
