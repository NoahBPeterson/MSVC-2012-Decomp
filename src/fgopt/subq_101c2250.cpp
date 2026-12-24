// build: ltcg
// @ 0x101c2250 forced inline ??F?$_Tree_const_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@QAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@std@@@std@@@std@@@std@@QAEAAV01@XZ#1 no
// (tried: a barrier in the iterator's constructor or a volatile store give the store, but move the pushes or widen the frame; exceptions
// on keep the EH frame; exceptions on with a nonthrowing _Xlength_error drop that frame, and the store with it)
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
