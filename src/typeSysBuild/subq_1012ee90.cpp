// @ 0x1012ee90 forced 0,1,2,3,5,7,9,10,15,4,6,8/11,12,13,14
// Library unordered_map member from typeSysBuild.obj:
// std::_Hash<std::_Umap_traits<unsigned int, unsigned int,
//     std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
//     UTCPoolAllocator<38, std::pair<unsigned int, unsigned int> >, false> >::rehash
//
// Same hand-declaration convention as subq_101e6fe0.cpp: names and layout shape the
// identical mangled names, _Init/_Reinsert stay calls as in the original.
#include "pool.h"
#include <utility>

extern const char g_100282f4[];   // "invalid hash bucket count", a named global in the original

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
        { _Ptr = _Pnode; }

    _Nodeptr _Ptr;                              // pointer to node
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
    };

template<class _Ty> class _Hash_vec {
public:
    unsigned int max_size() const
        { return (0xffffffffu / sizeof(_Ty)); }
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

__declspec(dllimport) __declspec(noreturn) void __cdecl _Xout_of_range(const char *);

template<class _Traits> class _Hash {
public:
    typedef typename _Traits::key_type key_type;
    typedef typename _Traits::value_type value_type;
    typedef unsigned int size_type;
    typedef _List_val<_List_simple_types<value_type> > _Mylist;
    typedef _List_unchecked_iterator<_Mylist> _Unchecked_iterator;
    typedef _List_unchecked_const_iterator<_Mylist> _Unchecked_const_iterator;
    typedef _Hash_vec<_Unchecked_iterator> _Myvec;

    enum { _Min_buckets = 8 };

    size_type size() const
        { return (_List._Mysize); }

    float max_load_factor() const
        { return (_Max_bucket_size); }

    void rehash(size_type _Buckets)
        {   // rebuild table with at least _Buckets buckets
        size_type _Maxsize = _Vec.max_size() / 4;
        size_type _Newsize = _Min_buckets;

        for (; _Newsize < _Buckets && _Newsize < _Maxsize; )
            _Newsize *= 2;                  // double until big enough
        if (_Newsize < _Buckets)
            _Xout_of_range(g_100282f4);
        for (float _Size = (float)size();
            max_load_factor() < _Size / _Newsize && _Newsize < _Maxsize; )
            _Newsize *= 2;                  // double until load factor okay

        _Init(_Newsize);
        _Reinsert();
        }

protected:
    void _Init(size_type _Buckets);
    void _Reinsert();

    _Mylist _List;                              // list of elements, must initialize before _Vec
    _Myvec _Vec;                                // vector of list iterators, begin() then end()-1
    size_type _Mask;                            // the key mask
    size_type _Maxidx;                          // current maximum key value
    float _Max_bucket_size;                     // current maximum bucket size
    };

} // namespace std

typedef std::_Umap_traits<unsigned int, unsigned int,
    std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
    UTCPoolAllocator<38, std::pair<unsigned int, unsigned int> >, false> Uu38_traits;
typedef std::_Hash<Uu38_traits> Uu38_hash;

template void Uu38_hash::rehash(unsigned int);
