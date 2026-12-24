// build: ltcg
// @ 0x1012fa10 forced 0,1,2,3,4,6,7,8,12,13,14,15,16,17,18,9,19,20,23/5,10,11,24,21,22; counts entry=1000 bi@37.0=0:0:0 fill; speed off; shrinkwrap off
// Library unordered_map member from typeSysBuild.obj:
// std::_Hash<std::_Umap_traits<unsigned int, unsigned int,
//     std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
//     UTCPoolAllocator<37, std::pair<unsigned int, unsigned int> >, false> >::_Reinsert
//
// Hand-declared like subq_1012f870.cpp (the same _Hash): the original inlines _Insert, the hash, _End, _Insert_bucket and
// most comparisons, and keeps _Check_size, list::erase, one key comparison and two of the iterators' != as calls. The
// bodies here shape that; only names and layout matter.
#include "pool.h"
#include <utility>

namespace std {

struct _Iterator_base0 {
    };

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

    __forceinline void _Unchecked_splice(_Nodeptr _Where, _Nodeptr _First, _Nodeptr _Last)
        {	// splice [_First, _Last) before _Where
        _First->_Prev->_Next = _Last;
        _Last->_Prev->_Next = _Where;
        _Where->_Prev->_Next = _First;

        _Nodeptr _Pnode = _Where->_Prev;
        _Where->_Prev = _Last->_Prev;
        _Last->_Prev = _First->_Prev;
        _First->_Prev = _Pnode;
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

    __declspec(noinline) bool operator==(const _Myiter &) const;
    __forceinline bool _Same(const _Myiter &_Right) const     // the comparisons that the original inlined
        { return (_Ptr == _Right._Ptr); }
    __declspec(noinline) bool operator!=(const _Myiter &) const;

    _Nodeptr _Ptr;                              // pointer to node
    };

template<class _Mylist, class _Base>
bool _List_unchecked_const_iterator<_Mylist, _Base>::operator==(
    const _List_unchecked_const_iterator<_Mylist, _Base> &_Right) const
    {   // test for iterator equality; kept a call, as in the original
    return (_Ptr == _Right._Ptr);
    }

template<class _Mylist, class _Base>
bool _List_unchecked_const_iterator<_Mylist, _Base>::operator!=(
    const _List_unchecked_const_iterator<_Mylist, _Base> &_Right) const
    {   // test for iterator inequality; kept a call, as in the original
    return (!(*this == _Right));
    }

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
        { _Ptr = _Ptr->_Next; return (*this); }
    __forceinline _Myiter &operator--()
        { _Ptr = _Ptr->_Prev; return (*this); }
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

template<class _Mylist> class _List_const_iterator {
public:
    __forceinline _List_const_iterator(typename _Mylist::_Nodeptr _Pnode) : _Ptr(_Pnode) { }
    typename _Mylist::_Nodeptr _Ptr;
    };

template<class _Ty, class _Alloc>
class list : public _List_val<_List_simple_types<_Ty> > {
public:
    typedef _List_val<_List_simple_types<_Ty> > _Mylist;
    __declspec(noinline) _List_iterator<_Mylist> erase(_List_const_iterator<_Mylist> _Where)
        {   // stand-in body; kept a call
        _Nodeptr _Pnode = _Where._Ptr, _Next = _Pnode->_Next;
        _Pnode->_Prev->_Next = _Next;
        _Next->_Prev = _Pnode->_Prev;
        --_Mysize;
        return (_List_iterator<_Mylist>(_Next, this));
        }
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
    __declspec(noinline) bool operator()(const _Kty &, const _Kty &) const;
    };

template<class _Kty, class _Hasher, class _Keyeq>
bool _Uhash_compare<_Kty, _Hasher, _Keyeq>::operator()(
    const _Kty &_Keyval1, const _Kty &_Keyval2) const
    {   // kept a call, as in the original
    return (_Keyval1 != _Keyval2);
    }

template<class _Kty, class _Ty, class _Hasher, class _Alloc, bool _Multi>
class _Umap_traits : public _Hasher {
public:
    enum { _Multi_flag = _Multi };
    typedef _Alloc allocator_type;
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
    enum { _Multi = _Traits::_Multi_flag };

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

    __forceinline _Unchecked_iterator _End(size_type _Bucket);
    __forceinline size_type _Hashval(const key_type &_Keyval) const;

    __forceinline _Unchecked_iterator _Unchecked_end()
        { return (_Unchecked_iterator(_List._Myhead, &_List)); }

    __forceinline _Unchecked_iterator _Unchecked_begin()
        { return (_Unchecked_iterator(_List._Myhead->_Next, &_List)); }

    __forceinline iterator _Make_iter(_Unchecked_const_iterator _Where) const
        { return (iterator(_Where._Ptr, &_List)); }

    __forceinline _Unchecked_iterator _Buynode_if_nil(const value_type &, _Unchecked_iterator _Plist)
        {	// node exists, just return it
        return (_Plist);
        }

    __forceinline void _Destroy_if_not_nil(_Unchecked_iterator _Plist)
        {	// node exists, destroy it
        _List.erase(_List_const_iterator<_Mylist>(_Plist._Ptr));
        }

    __forceinline void _Insert_bucket(_Unchecked_iterator _Plist,
        _Unchecked_iterator _Where, size_type _Bucket);
    __declspec(noinline) void _Check_size();

    template<class _Valty, class _Nodety>
    __forceinline _Pairib _Insert(_Valty &&_Val, _Nodety _Pnode)
        {	// try to insert existing node with value _Val
        size_type _Bucket;
        _Unchecked_iterator _Where;

        _Bucket = _Hashval(this->_Kfn(_Val));
        _Where = _End(_Bucket);
        for (; !_Where._Same(_Begin(_Bucket)); )
            if (this->_Kfn(_Val) != this->_Kfn(*--_Where))
                ;	// still too high in bucket list
            else if (_Multi
                || ((_Traits &)*this)(this->_Kfn(*_Where), this->_Kfn(_Val)))
                {	// found insertion point, back up to it
                ++_Where;
                break;
                }
            else
                {	// discard new list element and return existing
                _Destroy_if_not_nil(_Pnode);
                return (_Pairib(_Make_iter(_Where), false));
                }

        _Unchecked_iterator _Plist =
            _Buynode_if_nil((_Valty &&)_Val, _Pnode);
        _Unchecked_iterator _Next = _Plist;

        if (!_Where._Same(++_Next))	// move element into place
            _List._Unchecked_splice(_Where._Ptr, _Plist._Ptr, _Next._Ptr);

        _Insert_bucket(_Plist, _Where, _Bucket);
        _Check_size();
        return (_Pairib(_Make_iter(_Plist), true));
        }

    void _Reinsert()
        {	// insert elements in [begin(), end())
        _Unchecked_iterator _Last = _Unchecked_end();
        if (_Unchecked_begin() != _Last)
            for (--_Last; ; )
                {	// reinsert elements in [begin(), _Last]
                _Unchecked_iterator _First = _Unchecked_begin();
                bool _Done = _First._Same(_Last);
                _Insert(*_First, _First);
                if (_Done)
                    break;
                }
        }
    };

template<class _Traits>
typename _Hash<_Traits>::_Unchecked_iterator _Hash<_Traits>::_End(size_type _Bucket)
    {   // end iterator for bucket _Bucket
    if (_Vec_lo(_Bucket)._Same(_Unchecked_end()))
        return (_Unchecked_end());
    _Unchecked_iterator _Ans = _Vec_hi(_Bucket);
    return (++_Ans);
    }

template<class _Traits>
typename _Hash<_Traits>::size_type _Hash<_Traits>::_Hashval(const key_type &_Keyval) const
    {   // FNV-1a over the key's bytes, as std::hash<_Kty> does, masked and wrapped to the table's size
    size_type _Hashed = 2166136261;
    for (size_type _Idx = 0; _Idx < sizeof(key_type); ++_Idx)
        _Hashed = (_Hashed ^ ((const unsigned char *)&_Keyval)[_Idx]) * 16777619;
    size_type _Num = _Hashed & _Mask;
    if (_Maxidx <= _Num)
        _Num -= (_Mask >> 1) + 1;
    return (_Num);
    }

template<class _Traits>
void _Hash<_Traits>::_Insert_bucket(_Unchecked_iterator _Plist,
        _Unchecked_iterator _Where, size_type _Bucket)
    {   // fix iterators after inserting _Plist before _Where
    if (_Vec_lo(_Bucket)._Same(_Unchecked_end()))
        {
        _Vec_lo(_Bucket) = _Plist;
        _Vec_hi(_Bucket) = _Plist;
        }
    else if (_Vec_lo(_Bucket)._Same(_Where))
        _Vec_lo(_Bucket) = _Plist;
    else if (++_Vec_hi(_Bucket) != _Plist)
        --_Vec_hi(_Bucket);
    }

template<class _Traits>
void _Hash<_Traits>::_Check_size()
    {   // stand-in body; kept a call
    if (_Maxidx <= _List._Mysize)
        _Maxidx = _List._Mysize;
    }

} // namespace std

typedef std::_Umap_traits<unsigned int, unsigned int,
    std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
    UTCPoolAllocator<37, std::pair<unsigned int, unsigned int> >, false> Uu37_traits;
typedef std::_Hash<Uu37_traits> Uu37_hash;

template void Uu37_hash::_Reinsert();
