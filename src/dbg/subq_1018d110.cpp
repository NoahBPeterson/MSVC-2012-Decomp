// @ 0x1018d110 forced 0,1,2,7,3,4,10,9,6,5,8; counts entry=1000 bi@1.0=0:0:0 fill; speed off; conv ??R?$_Uhash_compare@PBDVByteStringHash@Stl@@UByteStringEqualTo@2@@std@@QBE_NABQBD0@Z dead=0
// std::_Hash<std::_Umap_traits<const char *, unsigned int,
//     std::_Uhash_compare<const char *, Stl::ByteStringHash, Stl::ByteStringEqualTo>,
//     UTCPoolAllocator<4, std::pair<const char *, unsigned int> >, false> >::lower_bound
// from dbg.obj. The std pieces are hand-declared (as in subq_1018ca90.cpp): the list
// iterators' comparisons are calls in the original, so they stay declarations here.
namespace Stl {
    class ByteStringHash;
    struct ByteStringEqualTo;
}
template <int Pool, class T> class UTCPoolAllocator;

namespace std {

template <class K, class V> struct pair {
    K first;
    V second;
};

template <class T> struct _Simple_types {};
template <class Val> class _String_val : public _Simple_types<char> {};

// The base of the list iterators: a pointer to a node, and the comparisons.
template <class Val> class _String_const_iterator {
public:
    bool operator==(const _String_const_iterator &_Right) const;
    bool operator!=(const _String_const_iterator &_Right) const;
protected:
    void *_Ptr;
};

template <class Val> struct _List_simple_types {
    typedef Val value_type;
};

template <class Val>
__declspec(noinline) bool _String_const_iterator<Val>::operator==(
    const _String_const_iterator<Val> &_Right) const
{
    return (_Ptr == _Right._Ptr);
}

template <class Val>
__declspec(noinline) bool _String_const_iterator<Val>::operator!=(
    const _String_const_iterator<Val> &_Right) const
{
    return (_Ptr != _Right._Ptr);
}

template <class Val> class _List_val {
public:
    typedef typename Val::value_type value_type;
    struct _Node {
        _Node *_Next, *_Prev;
        value_type _Myval;
    };
    typedef _Node *_Nodeptr;
    _Nodeptr _Myhead;
    unsigned _Mysize;
};

template <class _Mylist> class _List_unchecked_const_iterator
    : public _String_const_iterator<_String_val<_Simple_types<char> > > {
public:
    typedef _List_unchecked_const_iterator<_Mylist> _Myiter;
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    typedef typename _Mylist::value_type &reference;
    _List_unchecked_const_iterator() { }
    __forceinline _List_unchecked_const_iterator(_Nodeptr _Pnode) { this->_Ptr = _Pnode; }
    __forceinline reference operator*() const
        { return (static_cast<_Nodeptr>(this->_Ptr)->_Myval); }
    __forceinline _Nodeptr _Mynode() const
        { return (static_cast<_Nodeptr>(this->_Ptr)); }
    __forceinline _Myiter &operator++()
        { this->_Ptr = static_cast<_Nodeptr>(this->_Ptr)->_Next; return (*this); }
};

template <class _Mylist> class _List_unchecked_iterator
    : public _List_unchecked_const_iterator<_Mylist> {
public:
    typedef _List_unchecked_iterator<_Mylist> _Myiter;
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    _List_unchecked_iterator() { }
    __forceinline _List_unchecked_iterator(_Nodeptr _Pnode)
        : _List_unchecked_const_iterator<_Mylist>(_Pnode) { }
    __forceinline _Myiter &operator++()
        { this->_Ptr = static_cast<_Nodeptr>(this->_Ptr)->_Next; return (*this); }
};

template <class _Mylist> class _List_const_iterator {
public:
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    __forceinline _List_const_iterator() : _Ptr(0) { }
    __forceinline _List_const_iterator(_Nodeptr _Pnode) : _Ptr(_Pnode) { }
    _Nodeptr _Ptr;
};

template <class T> class _Vector {
public:
    __forceinline T &operator[](unsigned _Pos) { return _Myfirst[_Pos]; }
    __forceinline const T &operator[](unsigned _Pos) const { return _Myfirst[_Pos]; }
    T *_Myfirst, *_Mylast, *_Myend;
};

template <class _Kty, class _Hasher, class _Keyeq> class _Uhash_compare {
public:
    bool operator()(const _Kty &, const _Kty &) const;
};

template <class _Kty, class _Ty, class _Traits, class _Alloc, bool _Maps> class _Umap_traits
    : public _Traits {
public:
    typedef _Kty key_type;
    typedef _Ty mapped_type;
    typedef pair<const _Kty, _Ty> value_type;
};

template <class _Traits> class _Hash {
public:
    typedef typename _Traits::key_type key_type;
    typedef typename _Traits::value_type value_type;
    typedef unsigned size_type;
    typedef _List_val<_List_simple_types<value_type> > _Mylist;
    typedef _List_unchecked_iterator<_Mylist> _Unchecked_iterator;
    typedef _List_unchecked_const_iterator<_Mylist> _Unchecked_const_iterator;
    typedef _List_const_iterator<_Mylist> const_iterator;

    const_iterator lower_bound(const key_type &_Keyval) const
        {   // find leftmost not less than _Keyval in nonmutable hash table
        size_type _Bucket = _Hashval(_Keyval);
        for (_Unchecked_const_iterator _Where = _Begin(_Bucket);
            _Where != const_cast<_Hash *>(this)->_End(_Bucket); ++_Where)
            if (!((_Traits &)*this)(_Kfn(*_Where), _Keyval))
                return (((_Traits &)*this)(_Keyval,
                    _Kfn(*_Where)) ? end() : _Make_iter(_Where));
        return (end());
        }

protected:
    __forceinline _Unchecked_const_iterator _Begin(size_type _Bucket) const { return (_Vec[2 * _Bucket]); }
    _Unchecked_iterator _End(size_type _Bucket);
    unsigned _Hashval(const key_type &_Keyval) const;
    static __forceinline const char *const &_Kfn(const value_type &_Val) { return (_Val.first); }

    __forceinline const_iterator end() const { return (const_iterator(_List._Myhead)); }
    __forceinline const_iterator _Make_iter(_Unchecked_const_iterator _Where) const
        { return (const_iterator(_Where._Mynode())); }

    _Mylist _List;
    _Vector<_Unchecked_iterator> _Vec;
    unsigned _Mask;
    unsigned _Maxidx;
    float _Max_bucket_size;
};

} // namespace std

typedef std::_Umap_traits<const char *, unsigned int,
    std::_Uhash_compare<const char *, Stl::ByteStringHash, Stl::ByteStringEqualTo>,
    UTCPoolAllocator<4, std::pair<const char *, unsigned int> >, false> StringOffsetTraits;
typedef std::_Hash<StringOffsetTraits> StringOffsetHash;

template StringOffsetHash::const_iterator
StringOffsetHash::lower_bound(const char *const &) const;
