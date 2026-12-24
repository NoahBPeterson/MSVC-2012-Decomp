// build: ltcg /EHs-c-
// @ 0x10166f60 forced 0,1,3/2; frame align pad; inline ??$insert@U?$pair@PAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@std@@@?$_Tree@V?$_Tmap_traits@PAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@UDtorMapSorter@@V?$UTCPoolAllocator@$07U?$pair@PAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@std@@@@$0A@@std@@@std@@QAE?AV?$_Tree_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@QAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@std@@@std@@@std@@@1@V?$_Tree_const_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@QAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@std@@@std@@@std@@@1@$$QAU?$pair@PAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@1@@Z no; inline ??$?0ABQAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@?$pair@PAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@std@@QAE@ABQAVTuple@@$$QAV?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@1@PAPAX@Z no; conv ??$?0ABQAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@?$pair@PAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@std@@QAE@ABQAVTuple@@$$QAV?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@1@PAPAX@Z dead=3
// DtorMap::operator[] from fgopt.obj, instantiated from the compiler's own headers. The original keeps insert and the pair
// constructor as calls, which is forced; the rest is the library's code.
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
// A call in the original. With the body in sight, c2 sees that it does nothing for the dead temporary and drops it.
template<> void DtorVec::_Tidy();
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
