// build: ltcg /GS
// @ 0x100fa640 forced 0,1,3,2; frame align pad
// std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
//     UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> > >::operator[](tagMOD *const &)
// from error.obj.
// The original link folded the calls, so the declarations below carry the kept names:
//  - _Lbound with the tagLOCBLK set tree's (error.obj, 0x100fa710),
//  - the tree iterator's operator== with _String_const_iterator<_String_val<_Simple_types<char>>>'s,
//  - less<tagMOD *> with less<unsigned int>'s (0x100fa750),
//  - insert with this map's own. It is only declared: /GS guards the pair because its address leaves
//    for a function that is not known here.
#include <utility>
#include <string.h>
#include "pool.h"

extern "C" {
extern int ___security_cookie;
void __cdecl __security_check_cookie(void *);
}

struct tagMOD;
struct tagLOCBLK;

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

// The original's less<tagMOD *> call kept the name of the less<unsigned int> body.
template<> struct less<unsigned int> {
    __declspec(noinline) bool operator()(const unsigned int &, const unsigned int &) const;
    };

}

bool std::less<unsigned int>::operator()(const unsigned int &_Left, const unsigned int &_Right) const
    {
    return (_Left < _Right);
    }

namespace std {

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
    typedef typename _Mytree::value_type value_type;

    _Tree_iterator() { }

    _Tree_iterator(_Nodeptr _Pnode, const _Mytree *_Plist)
        : _Mybase(_Pnode, _Plist) { }

    value_type *operator->() const
        { return (&this->_Mynode()->_Myval); }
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

    static const key_type &_Key(_Nodeptr _Pnode)
        { return (_Pnode->_Myval.first); }

    less<unsigned int> _Getcomp() const
        { return (less<unsigned int>()); }

    iterator end()
        { return (iterator(this->_Myhead, this)); }

    iterator lower_bound(const key_type &_Keyval)
        { return (iterator(_Lbound(_Keyval), this)); }

    template<class _Valty> iterator insert(const_iterator _Where, _Valty &&_Val);

protected:
    __declspec(noinline) _Nodeptr _Lbound(const key_type &_Keyval)
        {   // stand-in: the real body is a separate function, but it does read the key
        _Nodeptr _Pnode = this->_Myhead;
        if (_Keyval == _Pnode->_Myval)
            _Pnode = _Pnode->_Parent;
        return (_Pnode);
        }
    };

template<class _Traits> struct _TreeAccess : _Tree<_Traits> {
    typename _Tree<_Traits>::_Nodeptr Lbound(const typename _Traits::key_type &_Keyval)
        { return (this->_Lbound(_Keyval)); }
    };

template<class _Kty, class _Ty, class _Pr, class _Alloc> class map
    : public _Tree<_Tmap_traits<_Kty, _Ty, _Pr, _Alloc, false> > {
public:
    typedef _Tree<_Tmap_traits<_Kty, _Ty, _Pr, _Alloc, false> > _Mybase;
    typedef typename _Mybase::key_type key_type;
    typedef typename _Mybase::value_type value_type;
    typedef typename _Mybase::iterator iterator;
    typedef _Ty mapped_type;

    mapped_type &operator[](const key_type &_Keyval)
        {   // find element matching _Keyval or insert with default mapped
iterator _Where(
            (typename _Mybase::_Nodeptr)(void *)
            ((_TreeAccess<_Tset_traits<tagLOCBLK *, less<tagLOCBLK *>,
                UTCPoolAllocator<0, tagLOCBLK *>, false> > *)this)
                    ->Lbound(*(tagLOCBLK *const *)&_Keyval),
            this);
        less<unsigned int> _Pred = _Getcomp();
        if (_Where == this->end()
            || _Pred(reinterpret_cast<const unsigned int &>(_Keyval),
                reinterpret_cast<const unsigned int &>(this->_Key(_Where._Mynode()))))
            {   // a named pair: with a temporary the two iterators swap their stack slots
            pair<key_type, mapped_type> _Val(_Keyval, mapped_type());
            _Where = this->insert(_Where, std::forward<pair<key_type, mapped_type> >(_Val));
            }
        return (_Where->second);
        }
    };

} // namespace std

class WARNING_TABLE {
public:
    int data[631];
    WARNING_TABLE() { memset(this, 0, sizeof(*this)); }
};

typedef std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> > > WarningMap;

template WARNING_TABLE &WarningMap::operator[](tagMOD *const &);
