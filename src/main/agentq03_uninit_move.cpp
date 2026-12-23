// std::_Uninit_move for vector<unsigned long, UTCPoolAllocator<8, unsigned long> > from main.obj.
// The allocator's construct is out of line and does not read `this`, so the original leaves ecx as it
// finds it. It is named by its address (0x100f2610, UTCPoolAllocatorBase<T>::construct).

template<int Pool, class T> class UTCPoolAllocator;

namespace std {

struct _Nonscalar_ptr_iterator_tag {};

template<class _Alloc> struct _Wrap_alloc {};

}

void __stdcall sub_100f2610(unsigned long *dest, const unsigned long &value);

namespace std {

template<class _InIt, class _FwdIt, class _Alloc, class _Valty>
_FwdIt _Uninit_move(_InIt _First, _InIt _Last, _FwdIt _Dest, _Wrap_alloc<_Alloc> &_Al, _Valty *, _Nonscalar_ptr_iterator_tag)
{
    for (; _First != _Last; ++_Dest, ++_First)
        sub_100f2610(_Dest, *(_First));
    return _Dest;
}

// @ 0x100faba0 forced 0,1,3,2
template unsigned long *_Uninit_move<unsigned long *, unsigned long *, UTCPoolAllocator<8, unsigned long>, unsigned long>(
    unsigned long *, unsigned long *, unsigned long *, _Wrap_alloc<UTCPoolAllocator<8, unsigned long> > &, unsigned long *, _Nonscalar_ptr_iterator_tag);

}
