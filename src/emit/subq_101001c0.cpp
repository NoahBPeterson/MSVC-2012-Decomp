// @ 0x101001c0 forced 0,1,2,6/4,3,5
// std::_Tree<std::_Tmap_traits<_GUID, tagMOD *, IdScopeManager::LessGuid,
//     UTCPoolAllocator<4, std::pair<_GUID, tagMOD *> >, false> >::erase(first, last)
// from emit.obj. Same hand-declaration convention as subq_101b3010.cpp: the tree
// iterator is declared on top of _String_const_iterator because the original link
// folded their operator== into one body.
#include <utility>
#include <string.h>
#include "pool.h"

struct tagMOD;
struct _GUID {
    unsigned long a;
    unsigned short b, c;
    unsigned char d[8];
};
class IdScopeManager {
public:
    struct LessGuid {
        bool operator()(const _GUID &, const _GUID &) const;
    };
};

__declspec(noinline) bool IdScopeManager::LessGuid::operator()(const _GUID &a, const _GUID &b) const
{
    return memcmp(&a, &b, sizeof(_GUID)) < 0;
}

class LISTER_BUFFER {
public:
    struct ListBufferSorter {
        bool operator()(LISTER_BUFFER *, LISTER_BUFFER *) const;
    };
};

namespace std {

struct _Iterator_base0 {
    };

// The original link folded this map's tree members with the ones of the
// set<LISTER_BUFFER *> tree, so clear/erase are called through that instantiation.
template<class _Kty, class _Pr, class _Alloc, bool _Mfl> class _Tset_traits {
public:
    typedef _Kty key_type;
    typedef _Kty value_type;
    typedef _Pr key_compare;
    typedef _Alloc allocator_type;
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

    _Tree_val() : _Myhead(0), _Mysize(0) { }

    _Nodeptr _Myhead;
    size_type _Mysize;
    };

template<class _Mytree, class _Base = _Iterator_base0> class _Tree_unchecked_const_iterator
    : public _String_const_iterator<_String_val<_Simple_types<char> > > {
public:
    typedef _Tree_unchecked_const_iterator<_Mytree, _Base> _Myiter;
    typedef _String_const_iterator<_String_val<_Simple_types<char> > > _Mybase;
    typedef typename _Mytree::_Nodeptr _Nodeptr;

    _Tree_unchecked_const_iterator() { }

    _Tree_unchecked_const_iterator(_Nodeptr _Pnode, const _Mytree *)
        { _Mybase::_Ptr = _Pnode; }

    _Nodeptr _Mynode() const
        { return ((_Nodeptr)_Mybase::_Ptr); }

    _Myiter &operator++();   // the original keeps this call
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
        {   // the original link kept the set<LISTER_BUFFER *> tree's body
        ++(*(_Tree_unchecked_const_iterator<_Tree_val<_Tree_simple_types<LISTER_BUFFER *> > > *)(void *)this);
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
    typedef pair<const _Kty, _Ty> value_type;
    typedef _Pr key_compare;
    typedef _Alloc allocator_type;
    };

#define _DEBUG_LT_PRED(pred, x, y) ((pred)(x, y))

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

    key_compare _Getcomp() const
        { return (key_compare()); }

    static const key_type &_Key(_Nodeptr _Pnode)
        { return (_Pnode->_Myval.first); }

    iterator begin()
        { return (iterator(this->_Myhead->_Left, this)); }

    iterator end()
        { return (iterator(this->_Myhead, this)); }

    void clear();
    const_iterator erase(const_iterator _Where);   // as a set returns it; only the set's own is called

    iterator erase(const_iterator _First, const_iterator _Last);

    iterator find(const key_type &_Keyval)
        {   // find an element in mutable sequence that matches _Keyval
        iterator _Where = lower_bound(_Keyval);
        return (_Where == end()
            || _DEBUG_LT_PRED(this->_Getcomp(), _Keyval, this->_Key(_Where._Mynode()))
                    ? end() : _Where);
        }

    iterator lower_bound(const key_type &_Keyval)
        {   // find leftmost node not less than _Keyval
        return (iterator(_Lbound(_Keyval), this));
        }

protected:
    _Nodeptr _Lbound(const key_type &_Keyval)
        {   // find leftmost node not less than _Keyval
        _Nodeptr _Pnode = this->_Myhead->_Parent;
        _Nodeptr _Wherenode = this->_Myhead;   // end() if search fails

        while (!_Pnode->_Isnil)
            if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Pnode), _Keyval))
                _Pnode = _Pnode->_Right;   // descend right subtree
            else
                {   // _Pnode not less than _Keyval, remember it
                _Wherenode = _Pnode;
                _Pnode = _Pnode->_Left;   // descend left subtree
                }

        return (_Wherenode);   // return best remembered candidate
        }
    };

typedef _Tree<_Tset_traits<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter,
    UTCPoolAllocator<8, LISTER_BUFFER *>, false> > _ListerTree;

template<class _Traits>
typename _Tree<_Traits>::iterator _Tree<_Traits>::erase(const_iterator _First, const_iterator _Last)
    {   // erase [_First, _Last)
    if (_First == begin() && _Last == end())
        {   // erase all
        ((_ListerTree *)(void *)this)->clear();
        return (begin());
        }
    else
        {   // partial erase, one at a time
        while (_First != _Last)
            {
            const_iterator _Tmp = _First++;
            ((_ListerTree *)(void *)this)->erase(*(_ListerTree::const_iterator *)&_Tmp);
            }
        return (iterator((_Nodeptr)_First._Ptr, this));
        }
    }

template class _Tree<_Tmap_traits<_GUID, tagMOD *, IdScopeManager::LessGuid,
    UTCPoolAllocator<4, pair<_GUID, tagMOD *> >, false> >;

} // namespace std
