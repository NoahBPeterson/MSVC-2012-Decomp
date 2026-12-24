// build: ltcg
// std::_Uninit_copy for vector<unsigned long, UTCPoolAllocator<8, unsigned long> > from dbg.obj.
// The std pieces are hand-declared so the vector iterator's operator!= stays out of line;
// the construct target is the shared address 0x100f2610, declared __stdcall so the caller
// pushes both arguments and the callee pops them.
#include "pool.h"

namespace std {

template <class _Ty> struct _Simple_types {
    typedef _Ty value_type;
    typedef _Ty *pointer;
    typedef const _Ty *const_pointer;
    typedef _Ty &reference;
    typedef const _Ty &const_reference;
    typedef unsigned int size_type;
    typedef int difference_type;
};

template <class _Val> class _Vector_val {
public:
    typedef typename _Val::value_type value_type;
};

template <class _Iter> class _Vector_const_iterator {
public:
    typedef _Vector_const_iterator<_Iter> _Myiter;
    typedef typename _Iter::value_type value_type;
    typedef value_type *pointer;
    typedef value_type &reference;

    _Vector_const_iterator(pointer _Ptr) : _Ptr(_Ptr) {}
    _Vector_const_iterator(const _Myiter &_Right) : _Ptr(_Right._Ptr) {} // nontrivial: passed in memory
    __forceinline _Myiter &operator++() { ++_Ptr; return *this; }
    __forceinline reference operator*() const { return *_Ptr; }
    __declspec(noinline) bool operator!=(const _Myiter &_Right) const { return _Ptr != _Right._Ptr; }
protected:
    pointer _Ptr;
};

template <class _Iter> class _Vector_iterator : public _Vector_const_iterator<_Iter> {
public:
    typedef _Vector_iterator<_Iter> _Myiter;
    typedef _Vector_const_iterator<_Iter> _Mybase;
    typedef typename _Iter::value_type value_type;
    typedef value_type *pointer;
    typedef value_type &reference;

    _Vector_iterator(pointer _Ptr) : _Mybase(_Ptr) {}
    _Vector_iterator(const _Myiter &_Right) : _Mybase(_Right) {} // nontrivial: passed in memory
    __forceinline _Myiter &operator++() { ++this->_Ptr; return *this; }
    __forceinline reference operator*() const { return *this->_Ptr; }
};

struct _Nonscalar_ptr_iterator_tag {};

template <class _Alloc> struct _Wrap_alloc {};

template <class _InIt, class _FwdIt, class _Alloc>
_FwdIt _Uninit_copy(_InIt _First, _InIt _Last, _FwdIt _Dest,
    _Wrap_alloc<_Alloc> &_Al, _Nonscalar_ptr_iterator_tag);

}

void __stdcall sub_100f2610(unsigned long *dest, const unsigned long &value);

namespace std {

template <class _InIt, class _FwdIt, class _Alloc>
_FwdIt _Uninit_copy(_InIt _First, _InIt _Last, _FwdIt _Dest,
    _Wrap_alloc<_Alloc> &_Al, _Nonscalar_ptr_iterator_tag)
{   // copy [_First, _Last) to raw _Dest, construct each element
    for (; _First != _Last; ++_Dest, ++_First)
        sub_100f2610(_Dest, *_First);
    return _Dest;
}

typedef _Vector_iterator<_Vector_val<_Simple_types<unsigned long> > > ULongIt;

// @ 0x1018be70 forced counts entry=1000 bi@9.0=0:0:0 fill; speed off
template unsigned long *_Uninit_copy<ULongIt, unsigned long *, UTCPoolAllocator<8, unsigned long> >(
    ULongIt, ULongIt, unsigned long *, _Wrap_alloc<UTCPoolAllocator<8, unsigned long> > &,
    _Nonscalar_ptr_iterator_tag);

}
