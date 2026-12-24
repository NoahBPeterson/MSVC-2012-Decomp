// @ 0x1004eb60 forced 0,1,2,6/4,3,5
// refcounting.obj: _Tree<_Tmap_traits<int, RefLifetimeInfo *, less<int>,
//     UTCPoolAllocator<8, pair<int, RefLifetimeInfo *> >, false> >::erase(first, last).
// The original link folded the calls, so the declarations carry the kept names:
//  - the iterator comparisons with _String_const_iterator<_String_val<_Simple_types<char> > >'s,
//  - _Tree_unchecked_const_iterator::operator++ stays a call, to the one of the LISTER_BUFFER set's tree,
//  - clear with the LISTER_BUFFER set tree's (list.obj).
#include "pool.h"
#include <utility>

struct RefLifetimeInfo;

class LISTER_BUFFER {
public:
    struct ListBufferSorter;
};

namespace std {

struct _Iterator_base0 {
    };

template<class _Ty> struct _Simple_types {
    typedef _Ty value_type;
    typedef _Ty *pointer;
    typedef _Ty &reference;
    typedef const _Ty *const_pointer;
    typedef const _Ty &const_reference;
    typedef unsigned int size_type;
    typedef int difference_type;
    };

template<class _Ty> class _String_val {
public:
    typedef _Ty value_type;
    };

template<class _Myval> class _String_const_iterator : public _Iterator_base0 {
public:
    typedef _String_const_iterator<_Myval> _Myiter;

    _String_const_iterator(void *_Ptrarg = 0) : _Ptr(_Ptrarg) { }

    __declspec(noinline) bool operator==(const _Myiter &) const;
    __declspec(noinline) bool operator!=(const _Myiter &) const;

    void *_Ptr;
    };

template<class _Myval>
bool _String_const_iterator<_Myval>::operator==(const _Myiter &_Right) const
    {   // the original link kept one body for the tree and the string iterators
    return (_Ptr == _Right._Ptr);
    }

template<class _Myval>
bool _String_const_iterator<_Myval>::operator!=(const _Myiter &_Right) const
    {   // the original link kept one body for the tree and the string iterators
    return (!(*this == _Right));
    }

template<class _Value_type, class _Voidptr> struct _Tree_node {
    _Voidptr _Left;
    _Voidptr _Parent;
    _Voidptr _Right;
    char _Color;
    char _Isnil;
    _Value_type _Myval;
    };

template<class _Value_type> struct _Tree_node<_Value_type, void *> {
    typedef _Tree_node<_Value_type, void *> *_Nodeptr;
    _Nodeptr _Left;
    _Nodeptr _Parent;
    _Nodeptr _Right;
    char _Color;
    char _Isnil;
    _Value_type _Myval;
    };

template<class _Ty> struct _Tree_simple_types : public _Simple_types<_Ty> {
    typedef _Tree_node<_Ty, void *> _Node;
    typedef _Node *_Nodeptr;
    };

template<class _Mytree> class _Tree_const_iterator;
template<class _Mytree> class _Tree_iterator;

template<class _Val_types> class _Tree_val {
public:
    typedef _Tree_val<_Val_types> _Myt;
    typedef typename _Val_types::value_type value_type;
    typedef typename _Val_types::size_type size_type;
    typedef typename _Val_types::difference_type difference_type;
    typedef typename _Val_types::pointer pointer;
    typedef typename _Val_types::const_pointer const_pointer;
    typedef typename _Val_types::reference reference;
    typedef typename _Val_types::const_reference const_reference;
    typedef typename _Val_types::_Nodeptr _Nodeptr;

    typedef _Tree_const_iterator<_Myt> const_iterator;
    typedef _Tree_iterator<_Myt> iterator;

    _Nodeptr _Myhead;
    size_type _Mysize;
    };

template<class _Mytree, class _Base = _Iterator_base0> class _Tree_unchecked_const_iterator
    : public _String_const_iterator<_String_val<_Simple_types<char> > > {
public:
    typedef _Tree_unchecked_const_iterator<_Mytree> _Myiter;
    typedef _String_const_iterator<_String_val<_Simple_types<char> > > _Mybase;
    typedef typename _Mytree::_Nodeptr _Nodeptr;

    _Tree_unchecked_const_iterator() { }

    _Tree_unchecked_const_iterator(_Nodeptr _Pnode, const _Mytree *)
        { _Mybase::_Ptr = _Pnode; }

    _Nodeptr _Mynode() const
        { return ((_Nodeptr)_Mybase::_Ptr); }

    _Myiter &operator++();
    };

template<class _Mytree> class _Tree_const_iterator
    : public _Tree_unchecked_const_iterator<_Mytree> {
public:
    typedef _Tree_const_iterator<_Mytree> _Myiter;
    typedef _Tree_unchecked_const_iterator<_Mytree> _Mybase;
    typedef typename _Mytree::_Nodeptr _Nodeptr;

    _Tree_const_iterator() { }

    _Tree_const_iterator(_Nodeptr _Pnode, const _Mytree *_Plist)
        : _Mybase(_Pnode, _Plist) { }

    _Myiter &operator++()
        {
        ++(*(_Tree_unchecked_const_iterator<_Tree_val<_Tree_simple_types<LISTER_BUFFER *> > > *)this);
        return (*this);
        }

    _Myiter operator++(int)
        { _Myiter _Tmp = *this; ++*this; return (_Tmp); }
    };

template<class _Mytree> class _Tree_iterator
    : public _Tree_const_iterator<_Mytree> {
public:
    typedef _Tree_iterator<_Mytree> _Myiter;
    typedef _Tree_const_iterator<_Mytree> _Mybase;
    typedef typename _Mytree::_Nodeptr _Nodeptr;

    _Tree_iterator() { }

    _Tree_iterator(_Nodeptr _Pnode, const _Mytree *_Plist)
        : _Mybase(_Pnode, _Plist) { }

    };

template<class _Kty, class _Ty, class _Pr, class _Alloc, bool _Mfl> class _Tmap_traits {
public:
    typedef _Kty key_type;
    typedef _Ty mapped_type;
    typedef pair<const _Kty, _Ty> value_type;
    typedef _Pr key_compare;
    typedef _Alloc allocator_type;
    };

template<class _Kty, class _Pr, class _Alloc, bool _Mfl> class _Tset_traits {
public:
    typedef _Kty key_type;
    typedef _Kty value_type;
    typedef _Pr key_compare;
    typedef _Alloc allocator_type;
    };

template<class _Traits> class _Tree
    : public _Tree_val<_Tree_simple_types<typename _Traits::value_type> > {
public:
    typedef _Tree<_Traits> _Myt;
    typedef _Tree_val<_Tree_simple_types<typename _Traits::value_type> > _Mybase;
    typedef typename _Traits::key_type key_type;
    typedef typename _Traits::value_type value_type;
    typedef typename _Traits::key_compare key_compare;
    typedef typename _Mybase::_Nodeptr _Nodeptr;
    typedef typename _Mybase::iterator iterator;
    typedef typename _Mybase::const_iterator const_iterator;

    iterator begin()
        { return (iterator(this->_Myhead->_Left, this)); }

    iterator end()
        { return (iterator(this->_Myhead, this)); }

    __declspec(noinline) void clear()
        {   // stand-in: the real body is a separate function
        this->_Myhead->_Left = this->_Myhead;
        this->_Mysize = 0;
        }

    // Declared only: with a body here that has no side effects, the compiler drops the call from the loop.
    iterator erase(const_iterator _Where);

    iterator erase(const_iterator _First, const_iterator _Last)
        {   // erase [_First, _Last)
        if (_First == const_iterator(this->_Myhead->_Left, this) && _Last == const_iterator(this->_Myhead, this))
            {   // erase all
            ((_Tree<_Tset_traits<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter,
                UTCPoolAllocator<8, LISTER_BUFFER *>, false> > *)this)->clear();
            return (iterator(this->_Myhead->_Left, this));
            }
        else
            {   // partial erase, one at a time
            while (_First != _Last)
                erase(_First++);
            return (iterator((_Nodeptr)_First._Ptr, this));
            }
        }
    };

} // namespace std

typedef std::_Tree<std::_Tmap_traits<int, RefLifetimeInfo *, std::less<int>,
    UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> >, false> > RefLifetimeTree;

template RefLifetimeTree::iterator RefLifetimeTree::erase(
    RefLifetimeTree::const_iterator, RefLifetimeTree::const_iterator);
