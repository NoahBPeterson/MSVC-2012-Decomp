// build: ltcg
// @ 0x10166d90 open 95% frame: 4-byte pad, needs frame:align=pad
// The map's insert of a pair by rvalue, from fgopt.obj.
#include "tuple.h"
#include "pool.h"
#include <map>
#include <vector>
struct DtorMapSorter { bool operator()(Tuple *, Tuple *) const; };
typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > DtorVec;
typedef std::map<Tuple *, DtorVec, DtorMapSorter, UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> > > DtorMap;
typedef std::_Tree<std::_Tmap_traits<Tuple *, DtorVec, DtorMapSorter,
                                     UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> >, false> > DtorTree;
template DtorTree::_Pairib DtorTree::insert<std::pair<Tuple *, DtorVec> >(std::pair<Tuple *, DtorVec> &&);
