// @ 0x102290f0 forced 0,1,3,2; counts entry=1000 bi@5.0=0:0:0 fill; speed off
// std::_Uninit_copy<vector<unsigned int>::const_iterator, unsigned int *, allocator<unsigned int> >:
// constructs every element of a const vector range at raw storage through the wrapped allocator.
// build: ltcg
#include <new>

// The library pieces are declared here; the two callees the original keeps out of line are
// __declspec(noinline), the accessors and the allocator wrapper __forceinline (the build is for size).

namespace std {

struct _Nonscalar_ptr_iterator_tag {};

template <class _Ty>
struct _Simple_types {
    typedef _Ty value_type;
    typedef _Ty *pointer;
    typedef _Ty &reference;
};

template <class _Traits>
class _Vector_val {
public:
    typedef typename _Traits::value_type value_type;
    typedef typename _Traits::pointer pointer;
    typedef typename _Traits::reference reference;
    pointer _Myfirst;
    pointer _Mylast;
    pointer _Myend;
};

template <class _Myvec>
class _Vector_const_iterator {
public:
    typedef _Vector_const_iterator<_Myvec> _Myiter;
    typedef typename _Myvec::pointer _Tptr;
    typedef typename _Myvec::reference reference;
    _Vector_const_iterator() {}
    _Vector_const_iterator(_Tptr _Ptr, const _Myvec *) : _Ptr(_Ptr) {}
    bool operator==(const _Myiter &_Right) const { return (_Ptr == _Right._Ptr); }
    __declspec(noinline) bool operator!=(const _Myiter &_Right) const
        { return (!(*this == _Right)); }
    __forceinline _Myiter &operator++() { ++_Ptr; return *this; }
    __forceinline reference operator*() const { return (*_Ptr); }
    _Tptr _Ptr;
};

template <class _Ty>
class allocator {
public:
    template <class _U> struct rebind { typedef allocator<_U> other; };
    __declspec(noinline) void construct(_Ty *_Ptr, const _Ty &_Val)
        { ::new ((void *)_Ptr) _Ty(_Val); }
};

template <class _Alloc>
struct _Wrap_alloc {
    typedef _Alloc _Mybase;
    template <class _Ty> __forceinline void construct(_Ty *_Ptr, const _Ty &_Val)
        { _Myalloc.construct(_Ptr, _Val); }
    _Alloc _Myalloc;
};

template <class _InIt, class _FwdIt, class _Alloc>
_FwdIt _Uninit_copy(_InIt _First, _InIt _Last, _FwdIt _Dest, _Wrap_alloc<_Alloc> &_Al,
    _Nonscalar_ptr_iterator_tag)
{
    for (;;) {
        if (!(_First != _Last))
            break;
        _Al.construct(_Dest, *_First);
        ++_Dest;
        ++_First;
    }
    return (_Dest);
}

} // namespace std

typedef std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<unsigned int> > > UIntVecConstIter;

template unsigned int *std::_Uninit_copy<UIntVecConstIter, unsigned int *, std::allocator<unsigned int> >(
    UIntVecConstIter, UIntVecConstIter, unsigned int *, std::_Wrap_alloc<std::allocator<unsigned int> > &,
    std::_Nonscalar_ptr_iterator_tag);
