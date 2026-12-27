// @ 0x101be540 forced counts entry=1000 bi@5.0=0:0:0 fill; speed off; conv ??$construct@AAK@?$UTCPoolAllocatorBase@K@@QBEXQAKAAK@Z dead=0
// std::_Uninit_copy for move_iterator<vector<unsigned long>::iterator> into raw unsigned long,
// from dbg.obj. The original keeps the iterator's operator!= and the allocator's construct out of
// line and has no exception frame, so the library is compiled with _HAS_EXCEPTIONS 0. construct is in another
// file and does not read `this`: the original leaves it out of the call.
#define _HAS_EXCEPTIONS 0
#include <vector>
#include <memory>

template <class T> class UTCPoolAllocatorBase : public std::allocator<T> {
public:
    template<class U> void construct(T *const p, U &&value) const;
};
template <int Pool, class T> class UTCPoolAllocator : public UTCPoolAllocatorBase<T> {};

typedef std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<unsigned long> > > > MoveIt;
typedef std::_Wrap_alloc<UTCPoolAllocator<4, unsigned long> > PoolWrap;

template <> __declspec(noinline)
bool std::operator!=<MoveIt::iterator_type, MoveIt::iterator_type>(const MoveIt &_Left, const MoveIt &_Right)
{
    return !(_Left == _Right);
}

// The library's loop with its iterator members written out.
template <>
unsigned long *std::_Uninit_copy<MoveIt, unsigned long *, UTCPoolAllocator<4, unsigned long> >(
    MoveIt _First, MoveIt _Last, unsigned long *_Dest, PoolWrap &_Al, std::_Nonscalar_ptr_iterator_tag)
{
    unsigned long *&_Next = (unsigned long *&)_First;
    for (; _First != _Last; ++_Dest, ++_Next)
        static_cast<const UTCPoolAllocator<4, unsigned long> &>(_Al).construct(_Dest, *_Next);
    return _Dest;
}
