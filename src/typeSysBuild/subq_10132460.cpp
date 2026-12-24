// build: ltcg
// @ 0x10132460 forced 0,1,2,6,10,7,8,3/9,4,5,11; counts entry=1000 bi@25.0=0:0:0 fill; speed off; copyprop L27#3 off
// std::_Hash<std::_Umap_traits<unsigned int, unsigned int, std::_Uhash_compare<...>,
//     UTCPoolAllocator<38, std::pair<unsigned int, unsigned int> >, false> >::_Insert(
//     std::pair<unsigned int const, unsigned int> &,
//     std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<
//         std::pair<unsigned int const, unsigned int> > > >) from typeSysBuild.obj.
// The std pieces are declared by hand so the calls keep the original's shape: _End, the iterator
// comparison, the comparator, _Insert_bucket, _Check_size and the list erase stay calls, and the
// hash, the splice and the iterators inline.
#include "pool.h"

namespace std {

struct _Iterator_base0 { };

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

    __forceinline _String_const_iterator(void *_Ptrarg = 0) : _Ptr(_Ptrarg) { }

    __declspec(noinline) bool operator==(const _Myiter &) const;

    __forceinline bool operator!=(const _Myiter &_Right) const
        { return (!(*this == _Right)); }

    void *_Ptr;
};

template<class _Myval>
bool _String_const_iterator<_Myval>::operator==(const _Myiter &_Right) const
{   // the original link kept one body for the list and the string iterators
    return (_Ptr == _Right._Ptr);
}

template<class _Ty> struct _List_node {
    _List_node *_Next;
    _List_node *_Prev;
    _Ty _Myval;
};

template<class _Ty> struct _List_simple_types : public _Simple_types<_Ty> {
    typedef _List_node<_Ty> _Node;
    typedef _Node *_Nodeptr;
};

template<class _Mylist> class _List_unchecked_const_iterator;
template<class _Mylist> class _List_iterator;

template<class _Val_types> class _List_val : public _Val_types {
public:
    typedef typename _Val_types::value_type value_type;
    typedef typename _Val_types::_Nodeptr _Nodeptr;
    typedef _List_unchecked_const_iterator<_List_val> _Unchecked_const_iterator;
    typedef _List_iterator<_List_val> iterator;

    __forceinline void _Unchecked_splice(_Nodeptr _Where, _Nodeptr _First, _Nodeptr _Last)
        {   // splice [_First, _Last) before _Where
        _First->_Prev->_Next = _Last;
        _Last->_Prev->_Next = _Where;
        _Where->_Prev->_Next = _First;

        _Nodeptr _Pnode = _Where->_Prev;
        _Where->_Prev = _Last->_Prev;
        _Last->_Prev = _First->_Prev;
        _First->_Prev = _Pnode;
        }

    _Nodeptr _Myhead;                           // the list node before begin(), its end()
    unsigned int _Mysize;
};

template<class _Mylist> class _List_unchecked_const_iterator
    : public _String_const_iterator<_String_val<_Simple_types<char> > > {
public:
    typedef _List_unchecked_const_iterator<_Mylist> _Myiter;
    typedef _String_const_iterator<_String_val<_Simple_types<char> > > _Mybase;
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    typedef typename _Mylist::value_type value_type;
    typedef value_type &reference;

    __forceinline _List_unchecked_const_iterator() { }

    __forceinline _List_unchecked_const_iterator(_Nodeptr _Pnode, const _Mylist *)
        { _Mybase::_Ptr = _Pnode; }

    __forceinline _Nodeptr _Mynode() const
        { return ((_Nodeptr)_Mybase::_Ptr); }

    __forceinline _Myiter &operator++()
        { _Mybase::_Ptr = _Mynode()->_Next; return (*this); }

    __forceinline _Myiter &operator--()
        { _Mybase::_Ptr = _Mynode()->_Prev; return (*this); }

    __forceinline reference operator*() const
        { return (_Mynode()->_Myval); }
};

template<class _Mylist> class _List_iterator : public _List_unchecked_const_iterator<_Mylist> {
public:
    typedef _List_iterator<_Mylist> _Myiter;
    typedef _List_unchecked_const_iterator<_Mylist> _Mybase;
    typedef typename _Mylist::_Nodeptr _Nodeptr;

    __forceinline _List_iterator() { }
    __forceinline _List_iterator(_Nodeptr _Pnode, const _Mylist *) : _Mybase(_Pnode, 0) { }
};

template<class _Mylist> class _List_unchecked_iterator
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

    __forceinline _Myiter &operator--()
        { --(*(_Mybase *)this); return (*this); }
};

template<class _Mylist> class _List_const_iterator
    : public _List_unchecked_const_iterator<_Mylist> {
public:
    __forceinline _List_const_iterator(typename _Mylist::_Nodeptr _Pnode, const _Mylist *_Plist)
        : _List_unchecked_const_iterator<_Mylist>(_Pnode, _Plist) { }
};

template<class _Ty, class _Alloc> class list : public _List_val<_List_simple_types<_Ty> > {
public:
    typedef _List_val<_List_simple_types<_Ty> > _Mylist;
    __declspec(noinline) _List_iterator<_Mylist> erase(_List_const_iterator<_Mylist>);
};

// The pair that _Insert returns, with a constructor that is inlined under a profile too.
template<class _Mylist> struct pair<_List_iterator<_Mylist>, bool> {
    __forceinline pair(const _List_iterator<_Mylist> &_Val1, bool _Val2)
        : first(_Val1), second(_Val2) { }

    _List_iterator<_Mylist> first;
    bool second;
    };

template<class _Ty> class _Vector {
public:
    __forceinline _Ty &operator[](unsigned int _Pos)
        { return (_Myfirst[_Pos]); }

    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
};

template<class _Kty, class _Hasher, class _Keyeq> class _Uhash_compare {
public:
    __forceinline size_t operator()(const _Kty &_Keyval) const
        { return (_Hash_seq((const unsigned char *)&_Keyval, sizeof(_Kty))); }

    __declspec(noinline) bool operator()(const _Kty &_Keyval1, const _Kty &_Keyval2) const;
};

template<class _Kty, class _Hasher, class _Keyeq>
bool _Uhash_compare<_Kty, _Hasher, _Keyeq>::operator()(
    const _Kty &_Keyval1, const _Kty &_Keyval2) const
{   // test if _Keyval1 NOT equal to _Keyval2
    return (!(_Keyval1 == _Keyval2));
}

template<class _Kty, class _Ty, class _Tr, class _Alloc, bool _Mfl> class _Umap_traits
    : public _Tr {
public:
    typedef _Kty key_type;
    typedef pair<const _Kty, _Ty> value_type;
    typedef _Tr key_compare;
    typedef _Alloc allocator_type;
    enum { _Multi = _Mfl };
};

template<class _Traits> class _Hash : public _Traits {
public:
    typedef _Hash<_Traits> _Myt;
    typedef typename _Traits::key_type key_type;
    typedef typename _Traits::value_type value_type;
    typedef unsigned int size_type;
    typedef _List_val<_List_simple_types<value_type> > _Mylist;
    typedef _List_unchecked_iterator<_Mylist> _Unchecked_iterator;
    typedef _List_unchecked_const_iterator<_Mylist> _Unchecked_const_iterator;
    typedef typename _Mylist::iterator iterator;
    typedef pair<iterator, bool> _Pairib;

    __forceinline static const key_type &_Kfn(const value_type &_Val)
        { return (_Val.first); }

    __forceinline _Unchecked_iterator &_Vec_lo(size_type _Bucket)
        { return (_Vec[2 * _Bucket]); }

    __forceinline _Unchecked_iterator &_Vec_hi(size_type _Bucket)
        { return (_Vec[2 * _Bucket + 1]); }

    __forceinline _Unchecked_const_iterator _Unchecked_end() const
        { return (_Unchecked_const_iterator(_List._Myhead, 0)); }

    __forceinline _Unchecked_iterator _Begin(size_type _Bucket)
        { return (_Vec_lo(_Bucket)); }

    __forceinline iterator _Make_iter(_Unchecked_const_iterator _Where) const
        { return (iterator(_Where._Mynode(), &_List)); }

    __forceinline size_type _Hashval(const key_type &_Keyval) const
        {   // return hash value, masked and wrapped to current table size
        size_type _Num = ((_Traits &)*this)(_Keyval) & _Mask;
        if (_Maxidx <= _Num)
            _Num -= (_Mask >> 1) + 1;
        return (_Num);
        }

protected:
    __declspec(noinline) _Unchecked_iterator _End(size_type _Bucket);
    __declspec(noinline) void _Insert_bucket(_Unchecked_iterator _Plist,
                                            _Unchecked_iterator _Where, size_type _Bucket);
    __declspec(noinline) void _Check_size();

protected:
    __forceinline void _Destroy_if_not_nil(_Unchecked_iterator _Plist)
        { _List.erase(_List_const_iterator<_Mylist>(_Plist._Mynode(), &_List)); }

    __forceinline _Unchecked_iterator _Buynode_if_nil(value_type &,
                                                      _Unchecked_iterator &_Plist)
        { return (_Plist); }

    template<class _Valty, class _Nodety>
    _Pairib _Insert(_Valty &&_Val, _Nodety _Pnode)
        {   // try to insert existing node with value _Val
        size_type _Bucket;
        _Unchecked_iterator _Where;

        _Bucket = _Hashval(_Kfn(_Val));
        _Where = _End(_Bucket);
        for (; _Where != _Begin(_Bucket); )
            if (((_Traits &)*this)(_Kfn(_Val), _Kfn(*--_Where)))
                ;   // still too high in bucket list
            else if (_Multi
                || ((_Traits &)*this)(_Kfn(*_Where), _Kfn(_Val)))
                {   // found insertion point, back up to it
                ++_Where;
                break;
                }
            else
                {   // discard new list element and return existing
                _Destroy_if_not_nil(_Pnode);
                return (_Pairib(_Make_iter(_Where), false));
                }

        _Unchecked_iterator _Plist = _Buynode_if_nil(_Val, _Pnode);
        _Unchecked_iterator _Next = _Plist;

        if (_Where != ++_Next)   // move element into place
            _List._Unchecked_splice(_Where._Mynode(), _Plist._Mynode(), _Next._Mynode());

        _Insert_bucket(_Plist, _Where, _Bucket);
        _Check_size();
        return (_Pairib(_Make_iter(_Plist), true));
        }

    list<value_type, typename _Traits::allocator_type> _List; // list of elements, must initialize before _Vec
    _Vector<_Unchecked_iterator> _Vec;           // vector of list iterators, begin() then end()-1
    size_type _Mask;                            // the key mask
    size_type _Maxidx;                          // current maximum key value
    float _Max_bucket_size;                     // current maximum bucket size
};

} // namespace std

typedef std::_Umap_traits<unsigned int, unsigned int,
    std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
    UTCPoolAllocator<38, std::pair<unsigned int, unsigned int> >, false> Uu38Traits;
typedef std::_Hash<Uu38Traits> Uu38Hash;

template<class _Traits> struct _Hash_user : std::_Hash<_Traits> {
    typedef std::_Hash<_Traits> _Myb;
    void use(typename _Myb::value_type &_Val, typename _Myb::_Unchecked_iterator _It)
        { this->_Insert(_Val, _It); }
};

// The other maps hash keys of other sizes: with this caller the link keeps passing the size.
unsigned int hash_bytes(const unsigned char *_First, unsigned int _Count)
{
    return (std::_Hash_seq(_First, _Count) + 1);
}

void use_insert(Uu38Hash &h, Uu38Hash::value_type &v, Uu38Hash::_Unchecked_iterator it)
{
    _Hash_user<Uu38Traits>().use(v, it);
    (void)h;
}
