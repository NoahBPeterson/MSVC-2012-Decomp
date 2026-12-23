// @ 0x101e7ca0 forced frame align pad
// std::list<tagSYM *, UTCPoolAllocator<33, tagSYM *> >::_Insert(const_iterator, tagSYM * const &)
// vect.obj's copy of the list member, emitted by the explicit instantiation below.
// build: ltcg
#include "pool.h"
#include <list>

struct tagSYM;
typedef std::list<tagSYM *, UTCPoolAllocator<33, tagSYM *> > SymList;

// The original's out-of-line _Incsize was specialized for _Count == 1: it never reads its argument
// (cmp eax, 1 after max_size() - _Mysize - 1), so _Insert pushes a dead register instead of the constant.
template <>
void SymList::_Incsize(size_type)
{
    if (max_size() - _Mysize - 1 < 1)
        _Xlength_error("list<T> too long");
    _Mysize += 1;
}

template class std::list<tagSYM *, UTCPoolAllocator<33, tagSYM *> >;
