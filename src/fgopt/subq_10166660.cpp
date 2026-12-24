// build: ltcg
// @ 0x10166660 forced 0,2,3,9,21,22,4,7,8,10,15,17,19,20,16,18/1,5,6,11,12,13,14; reg this ebx
// Library tree member from fgopt.obj.
#include "tuple.h"
#include "pool.h"
#include <map>
#include <vector>
struct DtorMapSorter { bool operator()(Tuple *, Tuple *) const; };
typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > DtorVec;
typedef std::map<Tuple *, DtorVec, DtorMapSorter, UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> > > DtorMap;
typedef std::_Tree<std::_Tmap_traits<Tuple *, DtorVec, DtorMapSorter,
    UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> >, false> > DtorTree;
namespace std {
template<>
void DtorTree::_Destroy_if_not_nil(DtorTree::_Nodeptr);
}
template class std::map<Tuple *, DtorVec, DtorMapSorter, UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> > >;
