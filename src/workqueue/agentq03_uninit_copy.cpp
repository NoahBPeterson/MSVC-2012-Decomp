// std::_Uninit_copy for vector<tagNODE **, UTCPoolAllocator<28, tagNODE **> > from workqueue.obj.
// The allocator's construct is out of line and does not read `this`, so the original leaves ecx as it
// finds it. It is named by its address (0x100f2610, UTCPoolAllocatorBase<T>::construct).

struct tagNODE;

template<int Pool, class T> class UTCPoolAllocator;

namespace std {

struct _Nonscalar_ptr_iterator_tag {};

template<class _Alloc> struct _Wrap_alloc {};

}

void __stdcall sub_100f2610(tagNODE ***dest, tagNODE **const &value);

namespace std {

template<class _InIt, class _FwdIt, class _Alloc>
_FwdIt _Uninit_copy(_InIt _First, _InIt _Last, _FwdIt _Dest, _Wrap_alloc<_Alloc> &_Al, _Nonscalar_ptr_iterator_tag)
{
    for (; _First != _Last; ++_Dest, ++_First)
        sub_100f2610(_Dest, *_First);
    return _Dest;
}

// @ 0x100f30c0 exact
template tagNODE ***_Uninit_copy<tagNODE ***, tagNODE ***, UTCPoolAllocator<28, tagNODE **> >(
    tagNODE ***, tagNODE ***, tagNODE ***, _Wrap_alloc<UTCPoolAllocator<28, tagNODE **> > &, _Nonscalar_ptr_iterator_tag);

}
