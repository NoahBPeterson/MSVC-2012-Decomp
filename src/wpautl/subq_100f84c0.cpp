// @ 0x100f84c0 forced 0,2,1,3
// std::_Tree<std::_Tmap_traits<tagMOD *, WARNING_TABLE, ...> >::insert<_Iter> (range insert) from wpautl.obj.
// The std pieces are declared by hand so that the calls keep the original's shape: operator!= and the
// hint insert stay calls, and operator!= carries the ICF-folded _String_const_iterator name.
#include "pool.h"
#include <utility>
#include "warningtable.h"

struct tagMOD;
// Its size (0x9dc bytes) is read from the 0x9f0-byte node allocation and the 0x278-dword pair copy.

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
    typedef typename _Myval::value_type value_type;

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

template<class _Value_type> struct _Tree_node {
    _Tree_node *_Left;
    _Tree_node *_Parent;
    _Tree_node *_Right;
    char _Color;
    char _Isnil;
    _Value_type _Myval;
    };

template<class _Ty> struct _Tree_simple_types : public _Simple_types<_Ty> {
    typedef _Tree_node<_Ty> _Node;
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
    typedef _Tree_unchecked_const_iterator<_Mytree, _Base> _Myiter;
    typedef _String_const_iterator<_String_val<_Simple_types<char> > > _Mybase;
    typedef typename _Mytree::_Nodeptr _Nodeptr;
    typedef typename _Mytree::reference reference;

    _Tree_unchecked_const_iterator() { }

    _Tree_unchecked_const_iterator(_Nodeptr _Pnode, const _Mytree *)
        { _Mybase::_Ptr = _Pnode; }

    reference operator*() const
        { return (((_Nodeptr)_Mybase::_Ptr)->_Myval); }

    _Myiter &operator++();                   // the original keeps this call

    _Nodeptr _Mynode() const
        { return ((_Nodeptr)_Mybase::_Ptr); }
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

    _Myiter &operator++() { ++(*(_Tree_unchecked_const_iterator<_Mytree> *)this); return *this; }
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

    _Myiter &operator++() { ++(*(_Tree_const_iterator<_Mytree> *)this); return *this; }
    };

template<class _Kty, class _Ty, class _Pr, class _Alloc, bool _Mfl> class _Tmap_traits {
public:
    typedef _Kty key_type;
    typedef pair<const _Kty, _Ty> value_type;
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
    typedef typename _Mybase::_Nodeptr _Nodeptr;
    typedef typename _Mybase::iterator iterator;
    typedef typename _Mybase::const_iterator const_iterator;

    const_iterator end() const
        { return (const_iterator(this->_Myhead, this)); }

    iterator insert(const_iterator _Where, const value_type &_Val);   // the original keeps this call

    template<class _Iter>
    void insert(_Iter _First, _Iter _Last)
        {   // insert [_First, _Last) one at a time
        for (; _First != _Last; ++_First)
            insert(end(), *_First);
        }
    };

typedef _Tmap_traits<tagMOD *, WARNING_TABLE, less<tagMOD *>,
    UTCPoolAllocator<48, pair<tagMOD *, WARNING_TABLE> >, false> WarningTraits;
typedef _Tree<WarningTraits> WarningTree;

template void WarningTree::insert<WarningTree::const_iterator>(
    WarningTree::const_iterator, WarningTree::const_iterator);

} // namespace std
