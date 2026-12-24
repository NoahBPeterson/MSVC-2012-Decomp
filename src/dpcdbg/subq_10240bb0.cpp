// build: ltcg
// @ 0x10240bb0 open 96% frame: only the frame size differs. The original has a dead 4-byte slot at [ebp-12], below the pair at [ebp-8]; frame:align=pad puts it on top and moves the pair. The pair and the erase result are one slot colour, so slot/corder/sswap are refused. Naming the results, the tag or a copy of _First, and the plain library body, change nothing.
// std::_Tree<_Tmap_traits<tagSYM *, tagSYMBOL *, ...>>::erase(tagSYM * const &) from dpcdbg.obj.
#include "fleet/list_s050.h"
#include <map>
#include <set>

typedef std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> > ListerSet;
typedef std::_Tmap_traits<tagSYM *, tagSYMBOL *, std::less<tagSYM *>,
    UTCPoolAllocator<0, std::pair<tagSYM *, tagSYMBOL *> >, true> SymTraits;
typedef std::_Tree<SymTraits> SymTree;
typedef SymTree::iterator SymIter;

// The original link folded _Tree::erase(first, last) of this map with the one of
// ListerSet, and kept the set's name; route the call through the set type.
struct ListerSetAccess : ListerSet {
    iterator Erase(SymIter first, SymIter last)
    {
        return erase(iterator((_Nodeptr)first._Ptr, this), iterator((_Nodeptr)last._Ptr, this));
    }
};

namespace std {
// The original keeps the distance walk out of line.
template<> __declspec(noinline)
void _Distance2(SymIter _First, SymIter _Last, unsigned int &_Off, bidirectional_iterator_tag)
{
    for (; _First != _Last; ++_First)
        ++_Off;
}

template<>
SymTree::size_type SymTree::erase(tagSYM * const &_Keyval)
{
    _Pairii _Where = equal_range(_Keyval);
    size_type _Num = 0;
    _Distance(_Where.first, _Where.second, _Num);
    ((ListerSetAccess *)this)->Erase(_Where.first, _Where.second);
    return (_Num);
}
}

template class std::_Tree<SymTraits>;
