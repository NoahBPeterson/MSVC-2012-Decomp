// @ 0x10133f10 forced conv ??R?$_Uhash_compare@KU?$hash@K@std@@U?$equal_to@K@2@@std@@QBE_NABK0@Z dead=0; speed off; counts entry=1000 bi@25.0=0:0:0 fill; frame align pad
// Library unordered_multimap member from typeSysBuild.obj:
// std::_Hash<std::_Umap_traits<unsigned long, std::pair<tagMOD *, tagSYMBOL *>,
//     std::_Uhash_compare<unsigned long, std::hash<unsigned long>, std::equal_to<unsigned long> >,
//     UTCPoolAllocator<34, std::pair<unsigned long, std::pair<tagMOD *, tagSYMBOL *> > >, true> >::_Insert
// for a value without a node; the twin of subq_10133d10.cpp, which has one already.
//
// Hand-declared std pieces (the compiler's own <xhash>/<xlist> define the helpers inline; the
// original keeps _Hashval, _End, the list iterator comparisons, the key comparison, the list
// splice, _Insert_bucket and _Check_size as calls). Only the names and the layout matter;
// nothing here runs. The original has no exception frame: the library was compiled with
// _HAS_EXCEPTIONS 0, and with _Multi = true the "already there" branch is dead.
template<int _Pool, class _Ty> class UTCPoolAllocator;

struct tagMOD;
struct tagSYMBOL;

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

struct _Nil {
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

    __declspec(noinline) bool operator==(const _Myiter &) const;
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

    __forceinline _Myiter() { }
    __forceinline _Myiter(_Nodeptr _Pnode, const _Mylist *_Plist)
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
    __forceinline _List_iterator() { }
    __forceinline _List_iterator(typename _Mylist::_Nodeptr _Pnode)
        : _List_unchecked_const_iterator<_Mylist>(_Pnode, 0) { }
    };

template<class _Ty, class _Alloc> class list : public _List_val<_List_simple_types<_Ty> > {
public:
    typedef _List_val<_List_simple_types<_Ty> > _Mybase;
    typedef typename _Mybase::_Nodeptr _Nodeptr;
    __forceinline static _Nodeptr &_Nextnode(_Nodeptr _Pnode) { return (_Pnode->_Next); }
    __forceinline static _Nodeptr &_Prevnode(_Nodeptr _Pnode) { return (_Pnode->_Prev); }
    __forceinline void _Unchecked_splice(_List_unchecked_const_iterator<_Mybase> _Where,
        _List_unchecked_const_iterator<_Mybase> _First,
        _List_unchecked_const_iterator<_Mybase> _Last)
        {   // splice [_First, _Last) before _Where
        _Nextnode(_Prevnode(_First._Ptr)) = _Last._Ptr;
        _Nextnode(_Prevnode(_Last._Ptr)) = _Where._Ptr;
        _Nextnode(_Prevnode(_Where._Ptr)) = _First._Ptr;

        _Nodeptr _Pnode = _Prevnode(_Where._Ptr);
        _Prevnode(_Where._Ptr) = _Prevnode(_Last._Ptr);
        _Prevnode(_Last._Ptr) = _Prevnode(_First._Ptr);
        _Prevnode(_First._Ptr) = _Pnode;
        }
    template<class _Valty>
    void _Insert(_List_unchecked_const_iterator<_Mybase> _Where, _Valty &&_Val);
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
    bool operator()(const _Kty &, const _Kty &) const;
    };

template<class _Kty, class _Ty, class _Hasher, class _Alloc, bool _Multi>
class _Umap_traits : public _Hasher {
public:
    typedef _Kty key_type;
    typedef _Ty mapped_type;
    typedef _Alloc allocator_type;
    typedef pair<const _Kty, _Ty> value_type;

    template<class _Ty1, class _Ty2>
    __forceinline static const _Kty &_Kfn(const pair<_Ty1, _Ty2> &_Val)
        { return (_Val.first); }
    };

template<class _Traits> class _Hash : public _Traits {
public:
    typedef _Traits _Mytraits;
    typedef typename _Traits::key_type key_type;
    typedef typename _Traits::value_type value_type;
    typedef unsigned int size_type;
    typedef typename _Traits::allocator_type _Alloc;
    typedef list<value_type, _Alloc> _Mylist;
    typedef _List_val<_List_simple_types<value_type> > _List_val_t;
    typedef _List_unchecked_iterator<_List_val_t> _Unchecked_iterator;
    typedef _List_unchecked_const_iterator<_List_val_t> _Unchecked_const_iterator;
    typedef _Hash_vec<_Unchecked_iterator> _Myvec;
    typedef _List_iterator<_List_val_t> iterator;
    typedef pair<iterator, bool> _Pairib;

protected:
    size_type _Hashval(const key_type &_Keyval) const;

    __forceinline _Unchecked_iterator _Begin(size_type _Bucket)
        { return (_Vec_lo(_Bucket)); }

    _Unchecked_iterator _End(size_type _Bucket);

    __forceinline _Unchecked_iterator &_Vec_lo(size_type _Bucket)
        { return (_Vec[2 * _Bucket]); }

    __forceinline _Unchecked_iterator &_Vec_hi(size_type _Bucket)
        { return (_Vec[2 * _Bucket + 1]); }

    __forceinline _Unchecked_iterator _Unchecked_begin()
        { return (_Unchecked_iterator(_List._Myhead->_Next, 0)); }

    __forceinline iterator _Make_iter(_Unchecked_iterator _Where)
        { return (iterator(_Where._Ptr)); }

    void _Insert_bucket(_Unchecked_iterator _Plist, _Unchecked_iterator _Where, size_type _Bucket);

    void _Check_size();

    template<class _Valty, class _Nodety>
    _Pairib _Insert(_Valty &&_Val, _Nodety)
        {   // try to insert existing node with value _Val
        size_type _Bucket;
        _Unchecked_iterator _Where;

        _Bucket = _Hashval(this->_Kfn(_Val));
        _Where = _End(_Bucket);
        // _Begin's value is taken once before the loop: the original's link knows that the
        // comparisons called in it change nothing and moves the two loads out.
        _Unchecked_iterator _First = _Begin(_Bucket);
        for (; ; )
            {
            if (!(_Where != _First))
                break;
            if ((*this)(_Kfn(_Val), _Kfn(*--_Where)))
                ;   // still too high in bucket list
            else
                {   // found insertion point, back up to it
                ++_Where;
                break;
                }
            }

        _List._Insert(_Unchecked_begin(), (_Valty &&)_Val);
        _Unchecked_iterator _Plist = _Unchecked_begin();
        _Unchecked_iterator _Next = _Plist;

        if (_Where != ++_Next)   // move element into place
            _List._Unchecked_splice(_Where, _Plist, _Next);

        _Insert_bucket(_Plist, _Where, _Bucket);
        _Check_size();
        return (_Pairib(_Make_iter(_Plist), true));
        }

    _Mylist _List;                              // list of elements, must initialize before _Vec
    _Myvec _Vec;                                // vector of list iterators, begin() then end()-1
    size_type _Mask;                            // the key mask
    size_type _Maxidx;                          // current maximum key value
    float _Max_bucket_size;                     // current maximum bucket size
    };

} // namespace std

typedef std::_Umap_traits<unsigned long, std::pair<tagMOD *, tagSYMBOL *>,
    std::_Uhash_compare<unsigned long, std::hash<unsigned long>, std::equal_to<unsigned long> >,
    UTCPoolAllocator<34, std::pair<unsigned long, std::pair<tagMOD *, tagSYMBOL *> > >, true> Mmod34_traits;
typedef std::_Hash<Mmod34_traits> Mmod34_hash;

template std::pair<Mmod34_hash::iterator, bool>
Mmod34_hash::_Insert<Mmod34_hash::value_type, std::_Nil>(Mmod34_hash::value_type &&, std::_Nil);
