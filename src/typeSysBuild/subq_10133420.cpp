// @ 0x10133420 forced 0,1,2,4,10,13,11,12,5,6,7/3,8,9,14; speed off; counts entry=1000 fill
// build: ltcg
// Library unordered_map member from typeSysBuild.obj:
// std::_Hash<std::_Umap_traits<unsigned int, tagRICHTYPE *,
//     std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
//     UTCPoolAllocator<37, std::pair<unsigned int, tagRICHTYPE *> >, false> >::_Insert<
//         std::pair<const unsigned int, tagRICHTYPE *> &, _List_unchecked_iterator<...> >.
//
// Hand-declared like subq_1012fc50.cpp: the original inlines the hash, _Hashval, _End, the
// iterator steps and _Unchecked_splice, and keeps erase, _Insert_bucket, _Check_size and
// _Uhash_compare::operator() as calls. The bodies here shape that; only names and layout matter.
template<int _Pool, class _Ty> class UTCPoolAllocator;

struct tagRICHTYPE;
class Tuple;

namespace std {

template<class _Ty> struct hash;
template<class _Ty> struct equal_to;

template<class _Ty1, class _Ty2> struct pair {
    _Ty1 first;
    _Ty2 second;
    __forceinline pair(const _Ty1 &_Val1, const _Ty2 &_Val2)
        : first(_Val1), second(_Val2) { }
    };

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

template<class _Mylist> class _List_const_iterator {
public:
    typename _Mylist::_Nodeptr _Ptr;
    };

// The original's erase call carries the folded name of list<Tuple *, UTCPoolAllocator<8, Tuple *> >::erase.
template<class _Ty, class _Alloc> class list {
public:
    typedef _List_iterator<_List_val<_List_simple_types<_Ty> > > iterator;
    typedef _List_const_iterator<_List_val<_List_simple_types<_Ty> > > const_iterator;
    iterator erase(const_iterator);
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
    __declspec(noinline) bool operator()(const _Kty &, const _Kty &) const;  // kept a call
    };

// Has a body here: the link then sees that it changes nothing and reads no `this`, moves the loads of _Begin out of
// the loop in _Insert and drops the `this` argument.
template<class _Kty, class _Hasher, class _Keyeq>
__declspec(noinline) bool _Uhash_compare<_Kty, _Hasher, _Keyeq>::operator()(const _Kty &_Left, const _Kty &_Right) const
    { return (_Left < _Right); }

template<class _Kty, class _Hasher, class _Keyeq>
typename _Uhash_compare<_Kty, _Hasher, _Keyeq>::size_type
_Uhash_compare<_Kty, _Hasher, _Keyeq>::operator()(const _Kty &_Keyval) const
    {   // FNV-1a over the key's bytes, as std::hash<_Kty> does
    size_type _Hash = 2166136261;
    for (size_type _Idx = 0; _Idx < sizeof(_Kty); ++_Idx)
        _Hash = (_Hash ^ ((const unsigned char *)&_Keyval)[_Idx]) * 16777619;
    return (_Hash);
    }

template<class _Kty, class _Ty, class _Uhash, class _Alloc, bool _Multi>
class _Umap_traits : public _Uhash {
public:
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

    _Mylist _List;                              // list of elements, must initialize before _Vec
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

    __forceinline _Unchecked_iterator _End(size_type _Bucket)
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
    __forceinline _Unchecked_iterator _Buynode_if_nil(_Valty &&, _Unchecked_iterator _Pnode)
        { return (_Pnode); }

    __forceinline void _Destroy_if_not_nil(_Unchecked_iterator _Pnode)
        {   // node exists, destroy it
        ((list<Tuple *, UTCPoolAllocator<8, Tuple *> > *)&_List)->erase(
            *(_List_const_iterator<_List_val<_List_simple_types<Tuple *> > > *)&_Pnode);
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
        size_type _Bucket = _Hashval(this->_Kfn(_Val));
        _Unchecked_iterator _Where = _End(_Bucket);
        for (; _Where != _Begin(_Bucket); )
            if (((_Uhash_compare<key_type, hash<key_type>, equal_to<key_type> > &)*this)(
                this->_Kfn(_Val), this->_Kfn(*--_Where)))
                ;   // still too high in bucket list
            else if (((_Uhash_compare<key_type, hash<key_type>, equal_to<key_type> > &)*this)(
                this->_Kfn(*_Where), this->_Kfn(_Val)))
                {   // found insertion point, back up to it
                ++_Where;
                break;
                }
            else
                {   // discard new list element and return existing
                _Destroy_if_not_nil(_Pnode);
                return (_Pairib(_Make_iter(_Where), false));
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

typedef std::_Umap_traits<unsigned int, tagRICHTYPE *,
    std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
    UTCPoolAllocator<37, std::pair<unsigned int, tagRICHTYPE *> >, false> Uric37_traits;
typedef std::_Hash<Uric37_traits> Uric37_hash;
typedef std::pair<const unsigned int, tagRICHTYPE *> Uric37_value;
typedef std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<Uric37_value> > > Uric37_unchecked;

template std::pair<Uric37_hash::iterator, bool> Uric37_hash::_Insert<Uric37_value &, Uric37_unchecked>(
    Uric37_value &, Uric37_unchecked);
