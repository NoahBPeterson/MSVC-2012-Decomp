// @ 0x101e7060 exact
// Library unordered_map member from typeSysBuild.obj:
// std::_Hash<std::_Umap_traits<unsigned int, unsigned int,
//     std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
//     UTCPoolAllocator<35, std::pair<unsigned int, unsigned int> >, false> >::_Insert_bucket
//
// The compiler's own <xhash> defines the list iterator operators inline, and this build then inlines them at
// the call sites (78 bytes), while the original calls them out of line (116 bytes). These declarations of
// the same classes shape the identical mangled names, and the operators are defined out of line with
// __declspec(noinline): c2 knows their bodies (so it allocates across the calls as it did in the original)
// but keeps the calls (as src/dpcdbg/sym_lookups.cpp does for the tree iterators). Only the names and the
// list layout matter; nothing here runs.
#include "pool.h"
#include <utility>

namespace std {

struct _Iterator_base0 {
    };

template<class _Ty> struct _List_simple_types {
    typedef _Ty value_type;
    };

template<class _Ty> class _List_val {
public:
    typedef typename _Ty::value_type value_type;
    typedef void *_Nodeptr;
    _Nodeptr _Myhead;                           // the list node before begin(), its end()
    unsigned int _Mysize;
    };

template<class _Mylist, class _Base = _Iterator_base0>
class _List_unchecked_const_iterator : public _Base {
public:
    typedef _List_unchecked_const_iterator<_Mylist, _Base> _Myiter;
    typedef typename _Mylist::_Nodeptr _Nodeptr;

    _List_unchecked_const_iterator() { }
    _List_unchecked_const_iterator(_Nodeptr _Pnode, const _Mylist *)
        { _Ptr = _Pnode; }                       // unchecked iterators do not adopt the list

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

    _Myiter(_Nodeptr _Pnode, const _Mylist *_Plist)
        : _Mybase(_Pnode, _Plist) { }

    _Myiter &operator++()
        { _Ptr = (_Nodeptr)*(_Nodeptr *)_Ptr; return (*this); }
    _Myiter &operator--()
        { _Ptr = ((_Nodeptr *)_Ptr)[1]; return (*this); }
    };

template<class _Ty> class _Hash_vec {
public:
    _Ty &operator[](unsigned int _Idx)
        { return (_Myfirst[_Idx]); }
    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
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
    typedef unsigned int size_type;
    typedef _List_val<_List_simple_types<value_type> > _Mylist;
    typedef _List_unchecked_iterator<_Mylist> _Unchecked_iterator;
    typedef _List_unchecked_const_iterator<_Mylist> _Unchecked_const_iterator;

    _Mylist _List;                              // list of elements, must initialize before _Vec
    _Hash_vec<_Unchecked_iterator> _Vec;         // vector of list iterators, begin() then end()-1
    size_type _Mask;                            // the key mask
    size_type _Maxidx;                          // current maximum key value
    float _Max_bucket_size;                      // current maximum bucket size

protected:
    _Unchecked_iterator &_Vec_lo(size_type _Bucket)
        { return (_Vec[2 * _Bucket]); }

    _Unchecked_iterator &_Vec_hi(size_type _Bucket)
        { return (_Vec[2 * _Bucket + 1]); }

    _Unchecked_iterator _Unchecked_end()
        { return (_Unchecked_iterator(_List._Myhead, &_List)); }

    void _Insert_bucket(_Unchecked_iterator _Plist,
        _Unchecked_iterator _Where, size_type _Bucket)
        {   // fix iterators after inserting _Plist before _Where
        if (_Vec_lo(_Bucket) == _Unchecked_end())
            {   // make bucket non-empty
            _Vec_lo(_Bucket) = _Plist;
            _Vec_hi(_Bucket) = _Plist;
            }
        else if (_Vec_lo(_Bucket) == _Where)
            _Vec_lo(_Bucket) = _Plist;           // move beginning back one element
        else if (++_Vec_hi(_Bucket) != _Plist)   // move end up one element
            --_Vec_hi(_Bucket);                 // or not
        }
    };

} // namespace std

typedef std::_Umap_traits<unsigned int, unsigned int,
    std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
    UTCPoolAllocator<35, std::pair<unsigned int, unsigned int> >, false> Uu35_traits;
typedef std::_Hash<Uu35_traits> Uu35_hash;

template void Uu35_hash::_Insert_bucket(Uu35_hash::_Unchecked_iterator,
    Uu35_hash::_Unchecked_iterator, unsigned int);
