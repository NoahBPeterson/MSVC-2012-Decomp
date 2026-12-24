// @ 0x1018cc20 forced 0,1,8,2,4,5,6,7/9,3,10; speed off; conv ??R?$_Uhash_compare@PBDVByteStringHash@Stl@@UByteStringEqualTo@2@@std@@QBE_NABQBD0@Z dead=0; counts entry=1000 bi@25.0=0:0:0 fill
// dbg.obj: _Hash::_Insert of the string-offset map (std::unordered_map<const char *, unsigned, ...>).
// The std classes are declared here by hand; what is a call in the original has no inline body.
namespace Stl {
    class ByteStringHash;
    struct ByteStringEqualTo;
}
template <int Pool, class T> class UTCPoolAllocator;

class Tuple;

namespace std {
template <class K, class V> struct pair {
    K first;
    V second;
    __forceinline pair(const K &k, const V &v) : first(k), second(v) {}
};

template <class T> class _Vector {
public:
    __forceinline T &operator[](unsigned _Pos) { return _Myfirst[_Pos]; }
    T *_Myfirst, *_Mylast, *_Myend;
};

template <class Val> struct _List_simple_types { typedef Val value_type; };
template <class Val> class _List_val;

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

template <class _Mylist> class _List_unchecked_const_iterator
    : public _String_const_iterator<_String_val<_Simple_types<char> > > {
public:
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    typedef typename _Mylist::value_type value_type;
    _List_unchecked_const_iterator() {}
    __forceinline _List_unchecked_const_iterator(_Nodeptr _Pnode) { this->_Ptr = _Pnode; }
    __forceinline _Nodeptr _Mynode() const { return static_cast<_Nodeptr>(this->_Ptr); }
    __forceinline value_type &operator*() const { return _Mynode()->_Myval; }
};

template <class _Mylist> class _List_unchecked_iterator : public _List_unchecked_const_iterator<_Mylist> {
public:
    typedef _List_unchecked_iterator<_Mylist> _Myiter;
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    _List_unchecked_iterator() {}
    __forceinline _List_unchecked_iterator(_Nodeptr _Pnode)
        : _List_unchecked_const_iterator<_Mylist>(_Pnode) {}
    __forceinline _Myiter &operator++() { this->_Ptr = static_cast<_Nodeptr>(this->_Ptr)->_Next; return *this; }
    __forceinline _Myiter &operator--() { this->_Ptr = static_cast<_Nodeptr>(this->_Ptr)->_Prev; return *this; }
};

template <class Val> class _List_val : public Val {
public:
    typedef typename Val::value_type value_type;
    struct _Node {
        _Node *_Next, *_Prev;
        value_type _Myval;
    };
    typedef _Node *_Nodeptr;
};

template <class _Mylist> class _List_iterator
    : public _List_unchecked_const_iterator<_Mylist> {
public:
    typedef _List_iterator<_Mylist> _Myiter;
    typedef _List_unchecked_const_iterator<_Mylist> _Mybase;
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    _List_iterator() {}
    __forceinline _List_iterator(_Nodeptr _Pnode) : _Mybase(_Pnode) {}
};

template <class _Mylist> class _List_const_iterator
    : public _List_unchecked_const_iterator<_Mylist> {
public:
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    __forceinline _List_const_iterator(_Nodeptr _Pnode) : _List_unchecked_const_iterator<_Mylist>(_Pnode) {}
};

template <class T, class A> class list {
public:
    typedef _List_val<_List_simple_types<T> > _Mylist;
    typedef _List_iterator<_Mylist> iterator;
    typedef _List_const_iterator<_Mylist> const_iterator;
    iterator erase(const_iterator _Where);
    unsigned _Mysize;
};

template <class K, class H, class Keq> class _Uhash_compare {
public:
    bool operator()(const K &_Left, const K &_Right) const;
};

template <class K, class T, class H, class A, bool Multi> class _Umap_traits
    : public H {
public:
    typedef K key_type;
    typedef T mapped_type;
    typedef pair<const K, T> value_type;
    typedef unsigned size_type;
    enum { _Multi = Multi };
};

template <class Traits> class _Hash {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::size_type size_type;
    typedef _List_val<_List_simple_types<value_type> > _Mylist;
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    typedef _List_unchecked_iterator<_Mylist> _Unchecked_iterator;
    typedef _List_iterator<_Mylist> iterator;
    typedef pair<iterator, bool> _Pairib;

protected:
    template <class _Pair> static __forceinline const key_type &_Kfn(const _Pair &_Val) { return _Val.first; }

    unsigned _Hashval(const key_type &_Keyval) const;
    _Unchecked_iterator _End(size_type _Bucket);
    void _Insert_bucket(_Unchecked_iterator _Plist, _Unchecked_iterator _Where, size_type _Bucket);
    void _Check_size();

    __forceinline _Unchecked_iterator &_Vec_lo(size_type _Bucket) { return _Vec[2 * _Bucket]; }
    __forceinline _Unchecked_iterator &_Vec_hi(size_type _Bucket) { return _Vec[2 * _Bucket + 1]; }
    __forceinline _Unchecked_iterator _Unchecked_end() { return _Unchecked_iterator(_Myhead); }
    __forceinline _Unchecked_iterator _Begin(size_type _Bucket) { return _Vec_lo(_Bucket); }

    __forceinline void _Unchecked_splice(_Unchecked_iterator _Where, _Unchecked_iterator _First,
        _Unchecked_iterator _Last)
    {
        _First._Mynode()->_Prev->_Next = _Last._Mynode();
        _Last._Mynode()->_Prev->_Next = _Where._Mynode();
        _Where._Mynode()->_Prev->_Next = _First._Mynode();

        _Nodeptr _Pnode = _Where._Mynode()->_Prev;
        _Where._Mynode()->_Prev = _Last._Mynode()->_Prev;
        _Last._Mynode()->_Prev = _First._Mynode()->_Prev;
        _First._Mynode()->_Prev = _Pnode;
    }

    __forceinline iterator _Make_iter(_Unchecked_iterator _Where) { return iterator(_Where._Mynode()); }

    __forceinline void _Destroy_if_not_nil(_Unchecked_iterator _Pnode)
    {
        reinterpret_cast<list<Tuple *, UTCPoolAllocator<8, Tuple *> > &>(*this).erase(
            list<Tuple *, UTCPoolAllocator<8, Tuple *> >::const_iterator(
                reinterpret_cast<list<Tuple *, UTCPoolAllocator<8, Tuple *> >::_Mylist::_Nodeptr>(
                    _Pnode._Mynode())));
    }

    template <class _Valty, class _Nodety>
    _Pairib _Insert(_Valty &&_Val, _Nodety _Pnode)
    {   // try to insert existing node with value _Val
        size_type _Bucket;
        _Unchecked_iterator _Where;

        _Bucket = _Hashval(_Kfn(_Val));
        _Where = _End(_Bucket);
        for (; _Where != _Begin(_Bucket); )
            if (((Traits &)*this)(_Kfn(_Val), _Kfn((--_Where)._Mynode()->_Myval)))
                ;   // still too high in bucket list
            else if (Traits::_Multi
                || ((Traits &)*this)(_Kfn(_Where._Mynode()->_Myval), _Kfn(_Val)))
                {   // found insertion point, back up to it
                ++_Where;
                break;
                }
            else
                {   // discard new list element and return existing
                _Destroy_if_not_nil(_Pnode);
                return (_Pairib(_Make_iter(_Where), false));
                }

        _Unchecked_iterator _Plist = _Pnode;
        _Unchecked_iterator _Next = _Plist;

        if (_Where != ++_Next)   // move element into place
            _Unchecked_splice(_Where, _Plist, _Next);

        _Insert_bucket(_Plist, _Where, _Bucket);
        _Check_size();
        return (_Pairib(_Make_iter(_Plist), true));
    }

private:
    _Nodeptr _Myhead;
    size_type _Mysize;
    _Vector<_Unchecked_iterator> _Vec;
};
} // namespace std

__declspec(noinline) bool std::_String_const_iterator<std::_String_val<std::_Simple_types<char> > >::operator==(
    const _String_const_iterator &_Right) const
{
    return (_Ptr == _Right._Ptr);
}

__declspec(noinline) bool std::_String_const_iterator<std::_String_val<std::_Simple_types<char> > >::operator!=(
    const _String_const_iterator &_Right) const
{
    return (!(*this == _Right));
}

typedef std::_Umap_traits<const char *, unsigned, std::_Uhash_compare<const char *, Stl::ByteStringHash, Stl::ByteStringEqualTo>,
                          UTCPoolAllocator<4, std::pair<const char *, unsigned> >, false> StringOffsetTraits;

typedef std::_Hash<StringOffsetTraits> StringOffsetHash;

extern void CheckSizeSideEffect(unsigned);

__declspec(noinline) unsigned StringOffsetHash::_Hashval(const key_type &_Keyval) const
{
    CheckSizeSideEffect((unsigned)(size_t)_Keyval);
    return ((unsigned)(size_t)_Keyval);
}

__declspec(noinline) StringOffsetHash::_Unchecked_iterator StringOffsetHash::_End(size_type _Bucket)
{
    if (_Vec_lo(_Bucket) == _Unchecked_end())
        return (_Unchecked_end());
    _Unchecked_iterator _Ans = _Vec_hi(_Bucket);
    return (++_Ans);
}

__declspec(noinline) void StringOffsetHash::_Insert_bucket(_Unchecked_iterator _Plist,
    _Unchecked_iterator _Where, size_type _Bucket)
{
    _Vec_lo(_Bucket) = _Plist;
}

extern void CheckSizeSideEffect(unsigned);

__declspec(noinline) void StringOffsetHash::_Check_size()
{
    CheckSizeSideEffect(_Mysize);
}

__declspec(noinline) bool std::_Uhash_compare<const char *, Stl::ByteStringHash, Stl::ByteStringEqualTo>::operator()(
    const char *const &_Left, const char *const &_Right) const
{
    return (_Left == _Right);
}

void InsertAt(StringOffsetHash *h, StringOffsetHash::value_type &val,
    StringOffsetHash::_Mylist::_Nodeptr node)
{
    struct Access : StringOffsetHash {
        void Insert(value_type &_Val, _Mylist::_Nodeptr _Node)
        {
            _Insert(_Val, _Unchecked_iterator(_Node));
        }
    };
    ((Access *)h)->Insert(val, node);
}
