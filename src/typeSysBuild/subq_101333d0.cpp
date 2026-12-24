// @ 0x101333d0 forced frame align pad
// Library unordered_map member from typeSysBuild.obj:
// std::_Hash<std::_Umap_traits<unsigned int, tagRICHTYPE *,
//     std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
//     UTCPoolAllocator<37, std::pair<unsigned int, tagRICHTYPE *> >, false> >::_Reinsert
//
// Hand-declared like subq_1012fc50.cpp: the compiler's own <xhash> defines the list iterator
// operators and _Insert inline; these declarations shape the identical mangled names and keep
// them calls, as in the original. Only the names and the list layout matter; nothing here runs.
// The original's operator!= carries the ICF-folded _String_const_iterator name, so the list
// iterator derives from that type (as in subq_100f84c0.cpp).
#include "pool.h"

struct tagRICHTYPE;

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

    bool operator==(const _Myiter &_Right) const
        { return (_Ptr == _Right._Ptr); }
    __declspec(noinline) bool operator!=(const _Myiter &) const;

    void *_Ptr;
    };

template<class _Myval>
bool _String_const_iterator<_Myval>::operator!=(const _Myiter &_Right) const
    {   // the original link kept one body for the list and the string iterators
    return (!(*this == _Right));
    }

template<class _Ty> struct _List_simple_types {
    typedef _Ty value_type;
    };

template<class _Ty> struct _List_node {
    _List_node *_Next;
    _List_node *_Prev;
    _Ty _Myval;
    };

template<class _Ty> class _List_val {
public:
    typedef typename _Ty::value_type value_type;
    typedef _List_node<value_type> *_Nodeptr;
    _Nodeptr _Myhead;                           // the list node before begin(), its end()
    unsigned int _Mysize;
    };

template<class _Mylist, class _Base = _Iterator_base0>
class _List_unchecked_const_iterator
    : public _String_const_iterator<_String_val<_Simple_types<char> > > {
public:
    typedef _List_unchecked_const_iterator<_Mylist, _Base> _Myiter;
    typedef _String_const_iterator<_String_val<_Simple_types<char> > > _Mybase;
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    typedef typename _Mylist::value_type &reference;

    _List_unchecked_const_iterator() { }
    _List_unchecked_const_iterator(_Nodeptr _Pnode, const _Mylist *)
        { _Mybase::_Ptr = _Pnode; }              // unchecked iterators do not adopt the list

    reference operator*() const
        { return (((_Nodeptr)_Mybase::_Ptr)->_Myval); }

    _Nodeptr _Mynode() const
        { return ((_Nodeptr)_Mybase::_Ptr); }
    };

template<class _Mylist>
class _List_unchecked_iterator
    : public _List_unchecked_const_iterator<_Mylist> {
public:
    typedef _List_unchecked_iterator<_Mylist> _Myiter;
    typedef _List_unchecked_const_iterator<_Mylist> _Mybase;
    typedef typename _Mylist::_Nodeptr _Nodeptr;

    _Myiter(_Nodeptr _Pnode, const _Mylist *_Plist)
        : _Mybase(_Pnode, _Plist) { }

    _Myiter &operator--()
        { _Mybase::_Ptr = ((_Nodeptr)_Mybase::_Ptr)->_Prev; return (*this); }
    };

template<class _Mylist>
class _List_iterator
    : public _List_unchecked_const_iterator<_Mylist> {
public:
    _List_iterator() { }
    };

template<class _Kty, class _Hasher, class _Keyeq>
class _Uhash_compare {
    };

template<class _Kty, class _Ty, class _Hasher, class _Alloc, bool _Multi>
class _Umap_traits {
public:
    typedef _Kty key_type;
    typedef pair<const _Kty, _Ty> value_type;
    };

template<class _Traits> class _Hash {
public:
    typedef typename _Traits::key_type key_type;
    typedef typename _Traits::value_type value_type;
    typedef _List_val<_List_simple_types<value_type> > _Mylist;
    typedef _List_unchecked_iterator<_Mylist> _Unchecked_iterator;
    typedef _List_unchecked_const_iterator<_Mylist> _Unchecked_const_iterator;
    typedef _List_iterator<_Mylist> iterator;
    typedef pair<iterator, bool> _Pairib;

protected:
    _Unchecked_iterator _Unchecked_begin()
        { return (_Unchecked_iterator(_List._Myhead->_Next, &_List)); }

    _Unchecked_iterator _Unchecked_end()
        { return (_Unchecked_iterator(_List._Myhead, &_List)); }

    template<class _Valty, class _Nodety>
    _Pairib _Insert(_Valty &&_Val, _Nodety _Pnode);

    void _Reinsert()
        {   // insert elements in [begin(), end())
        _Unchecked_iterator _Last = _Unchecked_end();
        if (_Unchecked_begin() != _Last)
            for (--_Last; ; )
                {   // reinsert elements in [begin(), _Last]
                _Unchecked_iterator _First = _Unchecked_begin();
                bool _Done = (_First == _Last);
                __assume(_Done != 2);            // keeps the comparison ahead of the call
                _Insert(*_First, _First);
                if (_Done)
                    break;
                }
        }

    _Mylist _List;                              // list of elements, must initialize before _Vec
    };

} // namespace std

typedef std::_Umap_traits<unsigned int, tagRICHTYPE *,
    std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
    UTCPoolAllocator<37, std::pair<unsigned int, tagRICHTYPE *> >, false> Uric37_traits;
typedef std::_Hash<Uric37_traits> Uric37_hash;

template void Uric37_hash::_Reinsert();
