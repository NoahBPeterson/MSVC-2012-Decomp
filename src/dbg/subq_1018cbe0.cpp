// dbg.obj: _Hash::_End of the string-offset map (std::unordered_map<const char *, unsigned, ...>).
// The std classes are declared here by hand; what is a call in the original has no inline body.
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

template <class T> class _Vector {
public:
    T &operator[](unsigned _Pos) { return _Myfirst[_Pos]; }
    T *_Myfirst, *_Mylast, *_Myend;
};

template <class Val> struct _List_simple_types { typedef Val value_type; };
template <class Val> class _List_val;

template <class T> struct _Simple_types {};
template <class Val> class _String_val : public _Simple_types<char> {};

// The base of the list iterators: a pointer to a node, and the comparison.
template <class Val> class _String_const_iterator {
public:
    bool operator==(const _String_const_iterator &_Right) const;
protected:
    void *_Ptr;
};

template <class _Mylist> class _List_unchecked_const_iterator
    : public _String_const_iterator<_String_val<_Simple_types<char> > > {
public:
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    _List_unchecked_const_iterator() {}
    _List_unchecked_const_iterator(_Nodeptr _Pnode) { this->_Ptr = _Pnode; }
};

template <class _Mylist> class _List_unchecked_iterator : public _List_unchecked_const_iterator<_Mylist> {
public:
    typedef _List_unchecked_iterator<_Mylist> _Myiter;
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    _List_unchecked_iterator() {}
    _List_unchecked_iterator(_Nodeptr _Pnode)
        : _List_unchecked_const_iterator<_Mylist>(_Pnode) {}
    _Myiter &operator++() { this->_Ptr = static_cast<_Nodeptr>(this->_Ptr)->_Next; return *this; }
};

template <class Val> class _List_val : public _List_simple_types<Val> {
public:
    typedef typename _List_simple_types<Val>::value_type value_type;
    struct _Node {
        _Node *_Next, *_Prev;
        value_type _Myval;
    };
    typedef _Node *_Nodeptr;
};

template <class K, class H, class Keq> class _Uhash_compare {};
template <class K, class T, class H, class A, bool Multi> class _Umap_traits {
public:
    typedef K key_type;
    typedef T mapped_type;
    typedef pair<const K, T> value_type;
    typedef unsigned size_type;
};

template <class Traits> class _Hash {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::size_type size_type;
    typedef _List_val<_List_simple_types<value_type> > _Mylist;
    typedef _List_unchecked_iterator<_Mylist> _Unchecked_iterator;
protected:
    _Unchecked_iterator &_Vec_lo(size_type _Bucket) { return _Vec[2 * _Bucket]; }
    _Unchecked_iterator &_Vec_hi(size_type _Bucket) { return _Vec[2 * _Bucket + 1]; }
    _Unchecked_iterator _Unchecked_end() { return _Unchecked_iterator(_Myhead); }
    _Unchecked_iterator _End(size_type _Bucket);
private:
    typename _Mylist::_Node *_Myhead;
    size_type _Mysize;
    _Vector<_Unchecked_iterator> _Vec;
};
} // namespace std

__declspec(noinline) bool std::_String_const_iterator<std::_String_val<std::_Simple_types<char> > >::operator==(
    const _String_const_iterator &_Right) const
{
    return (_Ptr == _Right._Ptr);
}

// @ 0x1018cbe0 forced 0,1,3,2
template <class Traits>
typename std::_Hash<Traits>::_Unchecked_iterator std::_Hash<Traits>::_End(size_type _Bucket)
{
    if (!(_Vec_lo(_Bucket) == _Unchecked_end()))
        {
        _Unchecked_iterator _Ans = _Vec_hi(_Bucket);
        return (++_Ans);
        }
    return (_Unchecked_end());
}

typedef std::_Umap_traits<const char *, unsigned, std::_Uhash_compare<const char *, Stl::ByteStringHash, Stl::ByteStringEqualTo>,
                          UTCPoolAllocator<4, std::pair<const char *, unsigned> >, false> StringOffsetTraits;

template class std::_Hash<StringOffsetTraits>;
