// build: ltcg
// std::_Uninit_move for vector<unsigned long, UTCPoolAllocator<8, unsigned long> > from main.obj.
// The allocator's construct is out of line and does not read `this`: the whole-program link leaves it out of the call.
#include <new>

template<class T> class UTCPoolAllocatorBase {
public:
    template<class U> __declspec(noinline) void construct(T *const p, U &&value) const { ::new ((void *)p) T((U &&)value); }
};
template<int Pool, class T> class UTCPoolAllocator : public UTCPoolAllocatorBase<T> {};

namespace std {

struct _Nonscalar_ptr_iterator_tag {};

template<class _Alloc> struct _Wrap_alloc : _Alloc {};

template<class _InIt, class _FwdIt, class _Alloc, class _Valty>
_FwdIt _Uninit_move(_InIt _First, _InIt _Last, _FwdIt _Dest, _Wrap_alloc<_Alloc> &_Al, _Valty *, _Nonscalar_ptr_iterator_tag)
{
    for (; _First != _Last; ++_Dest, ++_First)
        _Al.construct(_Dest, *_First);
    return _Dest;
}

// @ 0x100faba0 forced 0,1,3,2
template unsigned long *_Uninit_move<unsigned long *, unsigned long *, UTCPoolAllocator<8, unsigned long>, unsigned long>(
    unsigned long *, unsigned long *, unsigned long *, _Wrap_alloc<UTCPoolAllocator<8, unsigned long> > &, unsigned long *, _Nonscalar_ptr_iterator_tag);

}
