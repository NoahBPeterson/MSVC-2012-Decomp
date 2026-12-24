// build: ltcg
// @ 0x101320e0 forced 0,1,2,3,4,7,8,9,10,11,5,6/12; counts entry=1000 bi@25.0=0:0:0 fill; speed off
// Library unordered_multimap member from typeSysBuild.obj:
// std::_Hash<std::_Umap_traits<unsigned int, unsigned int,
//     std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
//     UTCPoolAllocator<37, std::pair<unsigned int, unsigned int> >, true> >::_Insert<
//         std::pair<const unsigned int, unsigned int>, std::_Nil>, for a value with no node yet.
//
// Hand-declared like subq_10132240.cpp (the same _Hash): the original inlines the hash, _Hashval, the comparison, the
// new node's insertion at the front and _Unchecked_splice, and keeps _End, _Buynode0, _Incsize, _Insert_bucket and
// _Check_size as calls. The bodies here shape that; only names and layout matter.
#include "pool.h"
#include <utility>

namespace std {

struct _Iterator_base0 {
    };

template<class _Ty> struct _List_simple_types {
    typedef _Ty value_type;
    };

template<class _Ty, class _Voidptr> struct _List_node {
    _List_node *_Next;
    _List_node *_Prev;
    _Ty _Myval;
    };

template<class _Ty> class _List_val {
public:
    typedef typename _Ty::value_type value_type;
    typedef _List_node<value_type, void *> *_Nodeptr;
    _Nodeptr _Myhead;                           // the list node before begin(), its end()
    unsigned int _Mysize;
    };

template<class _Ty, class _Alloc> struct _List_base_types {
    typedef _Ty value_type;
    };

template<bool _Al_has_storage, class _Alloc_types>
class _List_alloc : public _List_val<_List_simple_types<typename _Alloc_types::value_type> > {
public:
    __declspec(noinline) _Nodeptr _Buynode0(_Nodeptr _Next, _Nodeptr _Prev)
        {   // kept a call, which never reads this
        _Nodeptr _Pnode = (_Nodeptr)getmem(37, sizeof(*_Pnode));
        if (&_Pnode->_Next)
            _Pnode->_Next = _Next;
        if (&_Pnode->_Prev)
            _Pnode->_Prev = _Prev;
        return (_Pnode);
        }
    };

template<class _Ty, class _Alloc>
class list : public _List_alloc<false, _List_base_types<_Ty, _Alloc> > {
public:
    __forceinline void push_front(_Ty &&_Val)
        {   // the library's _Insert(_Unchecked_begin(), _Val)
        _Nodeptr _Where = _Myhead->_Next;
        _Nodeptr _Newnode = this->_Buynode0(_Where, _Where->_Prev);
        _Ty *_Ptr = &_Newnode->_Myval;
        if (_Ptr) {                 // what the library's placement new of the pair comes to
            const_cast<unsigned int &>(_Ptr->first) = _Val.first;
            _Ptr->second = _Val.second;
        }
        _Incsize(1);
        _Where->_Prev = _Newnode;
        _Newnode->_Prev->_Next = _Newnode;
        }

    __declspec(noinline) void _Incsize(unsigned int _Count)
        {   // kept a call; always adds 1 here, so nobody passes the count
        _Mysize += _Count;
        }
    };

template<class _Mylist, class _Base = _Iterator_base0>
class _List_unchecked_const_iterator : public _Base {
public:
    typedef _List_unchecked_const_iterator<_Mylist, _Base> _Myiter;
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    typedef typename _Mylist::value_type &reference;

    __forceinline _List_unchecked_const_iterator() { }
    __forceinline _List_unchecked_const_iterator(_Nodeptr _Pnode, const _Mylist *)
        { _Ptr = _Pnode; }                       // unchecked iterators do not adopt the list

    __forceinline reference operator*() const
        { return (_Ptr->_Myval); }

    __forceinline _Myiter &operator++()
        { _Ptr = (_Nodeptr)_Ptr->_Next; return (*this); }
    __forceinline _Myiter &operator--()
        { _Ptr = (_Nodeptr)_Ptr->_Prev; return (*this); }

    __forceinline bool operator==(const _Myiter &_Right) const
        { return (_Ptr == _Right._Ptr); }
    __forceinline bool operator!=(const _Myiter &_Right) const
        { return (!(*this == _Right)); }

    _Nodeptr _Ptr;                              // pointer to node
    };

template<class _Mylist>
class _List_unchecked_iterator
    : public _List_unchecked_const_iterator<_Mylist> {
public:
    typedef _List_unchecked_iterator<_Mylist> _Myiter;
    typedef _List_unchecked_const_iterator<_Mylist> _Mybase;
    typedef typename _Mylist::_Nodeptr _Nodeptr;

    __forceinline _List_unchecked_iterator() { }
    __forceinline _List_unchecked_iterator(_Nodeptr _Pnode, const _Mylist *_Plist)
        : _Mybase(_Pnode, _Plist) { }

    __forceinline _Myiter &operator++()
        { ++(*(_Mybase *)this); return (*this); }
    };

template<class _Mylist>
class _List_iterator
    : public _List_unchecked_const_iterator<_Mylist> {
public:
    typedef _List_unchecked_const_iterator<_Mylist> _Mybase;
    typedef typename _Mylist::_Nodeptr _Nodeptr;

    __forceinline _List_iterator() { }
    __forceinline _List_iterator(_Nodeptr _Pnode, const _Mylist *_Plist)
        : _Mybase(_Pnode, _Plist) { }
    };

// The pair that _Insert returns, with a constructor that is inlined under a profile too.
template<class _Mylist> struct pair<_List_iterator<_Mylist>, bool> {
    __forceinline pair(const _List_iterator<_Mylist> &_Val1, bool _Val2)
        : first(_Val1), second(_Val2) { }

    _List_iterator<_Mylist> first;
    bool second;
    };

template<class _Ty> class _Hash_vec {
public:
    __forceinline _Ty &operator[](unsigned int _Idx)
        { return (_Myfirst[_Idx]); }
    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
    };

template<class _Kty, class _Hasher, class _Keyeq>
class _Uhash_compare {
public:
    typedef unsigned int size_type;
    __forceinline size_type operator()(const _Kty &) const;   // the hash, inlined
    __forceinline bool operator()(const _Kty &, const _Kty &) const;
    };

template<class _Kty, class _Hasher, class _Keyeq>
typename _Uhash_compare<_Kty, _Hasher, _Keyeq>::size_type
_Uhash_compare<_Kty, _Hasher, _Keyeq>::operator()(const _Kty &_Keyval) const
    {   // FNV-1a over the key's bytes, as std::hash<_Kty> does
    size_type _Hash = 2166136261;
    for (size_type _Idx = 0; _Idx < sizeof(_Kty); ++_Idx)
        _Hash = (_Hash ^ ((const unsigned char *)&_Keyval)[_Idx]) * 16777619;
    return (_Hash);
    }

template<class _Kty, class _Hasher, class _Keyeq>
bool _Uhash_compare<_Kty, _Hasher, _Keyeq>::operator()(const _Kty &_Keyval1, const _Kty &_Keyval2) const
    {   // true while the keys differ
    return (!(_Keyval1 == _Keyval2));
    }

template<class _Kty, class _Ty, class _Uhash, class _Alloc, bool _Multi>
class _Umap_traits : public _Uhash {
public:
    typedef _Alloc allocator_type;
    using _Uhash::operator();
    typedef _Kty key_type;
    typedef pair<const _Kty, _Ty> value_type;

    __forceinline static const _Kty &_Kfn(const value_type &_Val)
        { return (_Val.first); }
    };

template<class _Traits> class _Hash : public _Traits {
public:
    typedef typename _Traits::key_type key_type;
    typedef typename _Traits::value_type value_type;
    typedef unsigned int size_type;
    typedef _List_val<_List_simple_types<value_type> > _Mylist;
    typedef _List_unchecked_iterator<_Mylist> _Unchecked_iterator;
    typedef _List_unchecked_const_iterator<_Mylist> _Unchecked_const_iterator;
    typedef _List_iterator<_Mylist> iterator;
    typedef pair<iterator, bool> _Pairib;
    typedef typename _Mylist::_Nodeptr _Nodeptr;

    list<value_type, typename _Traits::allocator_type> _List;                              // list of elements, must initialize before _Vec
    _Hash_vec<_Unchecked_iterator> _Vec;         // vector of list iterators, begin() then end()-1
    size_type _Mask;                            // the key mask
    size_type _Maxidx;                          // current maximum key value
    float _Max_bucket_size;                     // current maximum bucket size

protected:
    __forceinline _Unchecked_iterator &_Vec_lo(size_type _Bucket)
        { return (_Vec[2 * _Bucket]); }

    __forceinline _Unchecked_iterator &_Vec_hi(size_type _Bucket)
        { return (_Vec[2 * _Bucket + 1]); }

    __forceinline _Unchecked_iterator _Begin(size_type _Bucket)
        { return (_Vec_lo(_Bucket)); }

    __forceinline _Unchecked_iterator _Unchecked_end()
        { return (_Unchecked_iterator(_List._Myhead, &_List)); }

    __declspec(noinline) _Unchecked_iterator _End(size_type _Bucket)
        {   // end iterator for bucket _Bucket
        if (_Vec_lo(_Bucket) == _Unchecked_end())
            return (_Unchecked_end());
        _Unchecked_iterator _Ans = _Vec_hi(_Bucket);
        return (++_Ans);
        }

    __forceinline size_type _Hashval(const key_type &_Keyval) const
        {   // hash value, masked and wrapped to current table size
        size_type _Num = _Uhash_compare<key_type, hash<key_type>, equal_to<key_type> >::operator()(_Keyval) & _Mask;
        if (_Maxidx <= _Num)
            _Num -= (_Mask >> 1) + 1;
        return (_Num);
        }

    __forceinline void _Unchecked_splice(_Unchecked_const_iterator _Where,
        _Unchecked_const_iterator _First, _Unchecked_const_iterator _Last)
        {   // splice [_First, _Last) before _Where
        _Nextnode(_Prevnode(_First._Ptr)) = _Last._Ptr;
        _Nextnode(_Prevnode(_Last._Ptr)) = _Where._Ptr;
        _Nextnode(_Prevnode(_Where._Ptr)) = _First._Ptr;

        _Nodeptr _Pnode = _Prevnode(_Where._Ptr);
        _Prevnode(_Where._Ptr) = _Prevnode(_Last._Ptr);
        _Prevnode(_Last._Ptr) = _Prevnode(_First._Ptr);
        _Prevnode(_First._Ptr) = _Pnode;
        }

    __forceinline static _Nodeptr &_Nextnode(_Nodeptr _Pnode)
        { return ((_Nodeptr &)_Pnode->_Next); }
    __forceinline static _Nodeptr &_Prevnode(_Nodeptr _Pnode)
        { return ((_Nodeptr &)_Pnode->_Prev); }

    template<class _Valty>
    __forceinline _Unchecked_iterator _Buynode_if_nil(_Valty &&_Val, _Nil)
        {   // the node doesn't exist, make it
        _List.push_front((_Valty &&)_Val);
        return (_Unchecked_iterator(_List._Myhead->_Next, &_List));
        }

    void _Insert_bucket(_Unchecked_iterator, _Unchecked_iterator, size_type);
    void _Check_size();

public:
    __forceinline iterator _Make_iter(_Unchecked_const_iterator _Where) const
        { return (iterator(_Where._Ptr, &_List)); }

    __forceinline iterator end()
        { return (iterator(_List._Myhead, &_List)); }

protected:
    template<class _Valty, class _Nodety>
    _Pairib _Insert(_Valty &&_Val, _Nodety _Pnode)
        {   // try to insert existing node with value _Val
        size_type _Bucket;
        _Unchecked_iterator _Where;

        _Bucket = _Hashval(this->_Kfn(_Val));
        _Where = _End(_Bucket);
        for (; _Where != _Begin(_Bucket); )
            if (((_Uhash_compare<key_type, hash<key_type>, equal_to<key_type> > &)*this)(
                this->_Kfn(_Val), this->_Kfn(*--_Where)))
                ;   // still too high in bucket list
            else
                {   // found insertion point, back up to it
                ++_Where;
                break;
                }

        _Unchecked_iterator _Plist = _Buynode_if_nil((_Valty &&)_Val, _Pnode);
        _Unchecked_iterator _Next = _Plist;

        if (_Where != ++_Next)   // move element into place
            _Unchecked_splice(_Where, _Plist, _Next);

        _Insert_bucket(_Plist, _Where, _Bucket);
        _Check_size();
        return (_Pairib(_Make_iter(_Plist), true));
        }
    };

} // namespace std

typedef std::_Umap_traits<unsigned int, unsigned int,
    std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
    UTCPoolAllocator<37, std::pair<unsigned int, unsigned int> >, true> Muu37_traits;
typedef std::_Hash<Muu37_traits> Muu37_hash;
typedef std::pair<const unsigned int, unsigned int> Muu37_value;

template std::pair<Muu37_hash::iterator, bool> Muu37_hash::_Insert<Muu37_value, std::_Nil>(
    Muu37_value &&, std::_Nil);
