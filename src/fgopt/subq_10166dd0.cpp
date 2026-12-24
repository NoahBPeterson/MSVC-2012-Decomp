// build: ltcg
// @ 0x10166dd0 forced 0,7,8,9,10,15,1,2,4,5,6,12,13,3,11/14
// Library tree member from fgopt.obj. The comparator and the iterator comparison are real calls in
// the original, so they are kept out of line here.
#define _HAS_EXCEPTIONS 0
#include "tuple.h"
#include "pool.h"
#include <map>
#include <utility>
#include <vector>

struct DtorMapSorter {
    __declspec(noinline) bool operator()(Tuple *a, Tuple *b) const
    {	// compare the tuple positions
        return (unsigned short)a->field_24 < (unsigned short)b->field_24;
    }
};
typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > DtorVec;

namespace std {
typedef _Tree_simple_types<std::pair<Tuple *const, DtorVec> > DtorValTypes;
typedef _Tree_val<DtorValTypes> DtorVal;

template<>
bool _Tree_const_iterator<DtorVal>::operator==(const _Tree_const_iterator<DtorVal> &) const;
}

typedef std::map<Tuple *, DtorVec, DtorMapSorter, UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> > > DtorMap;
typedef std::_Tree<std::_Tmap_traits<Tuple *, DtorVec, DtorMapSorter,
    UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> >, false> > DtorTree;
namespace std {
template<>
__declspec(noinline) void DtorTree::_Destroy_if_not_nil(DtorTree::_Nodeptr _Newnode)
{	// node exists, destroy it
	// Destroying the node empties its vector; the pool keeps the storage.
	if (_Newnode->_Myval.second._Myfirst) {
		_Newnode->_Myval.second._Myfirst = 0;
		_Newnode->_Myval.second._Mylast = 0;
		_Newnode->_Myval.second._Myend = 0;
	}
}
}
template class std::map<Tuple *, DtorVec, DtorMapSorter, UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> > >;
