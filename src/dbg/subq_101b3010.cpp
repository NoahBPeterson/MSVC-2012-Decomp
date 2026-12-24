// build: ltcg
// @ 0x101b3010 forced 0,2,3,1
// std::_Tree<std::_Tmap_traits<_GUID, tagMOD *, IdScopeManager::LessGuid,
//     UTCPoolAllocator<4, std::pair<_GUID, tagMOD *> >, false> >::find from dbg.obj.
// The original link folded the tree iterator's operator== with
// _String_const_iterator<_String_val<_Simple_types<char>>>'s, so the tree iterator derives
// from that declaration and the comparison carries the folded name.
#include <utility>
#include <string.h>
#pragma intrinsic(memcmp)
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

// Defined here so the LTCG link knows its body (it never reads *this), as the
// original module did; the call in find keeps the real name.
__declspec(noinline) bool IdScopeManager::LessGuid::operator()(const _GUID &a, const _GUID &b) const
{
    return memcmp(&a, &b, sizeof(_GUID)) < 0;
}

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

template<class _Mytree> class _Tree_unchecked_const_iterator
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

    iterator end()
        { return (iterator(this->_Myhead, this)); }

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

template class _Tree<_Tmap_traits<_GUID, tagMOD *, IdScopeManager::LessGuid,
    UTCPoolAllocator<4, pair<_GUID, tagMOD *> >, false> >;

} // namespace std
