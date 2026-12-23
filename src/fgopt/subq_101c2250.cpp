// build: ltcg
// @ 0x101c2250 open 97% other: _Next default-init store (and [ebp-4],0) survives in the original (kept by its EH region before late removal); every other instruction matches
// Library map hint-insert member from fgopt.obj.
#define _HAS_EXCEPTIONS 0
#include "tuple.h"
#include "pool.h"
#include <map>
#include <vector>
struct DtorMapSorter {
    __declspec(noinline) bool operator()(Tuple *a, Tuple *b) const
    {	// compare the tuple positions
        return (unsigned short)a->field_24 < (unsigned short)b->field_24;
    }
};
typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > DtorVec;
typedef std::map<Tuple *, DtorVec, DtorMapSorter, UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> > > DtorMap;
typedef std::_Tree_val<std::_Tree_simple_types<std::pair<Tuple *const, DtorVec> > > DtorVal;
typedef std::_Tree_const_iterator<DtorVal> DtorCIter;
namespace std {
template<>
__declspec(noinline) bool DtorCIter::operator==(const DtorCIter& _Right) const
{	// test for iterator equality
	return (this->_Ptr == _Right._Ptr);
}
}
template class std::map<Tuple *, DtorVec, DtorMapSorter, UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> > >;
