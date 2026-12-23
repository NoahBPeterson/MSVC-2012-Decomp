// build: ltcg
// @ 0x10166740 exact
// @ 0x101c2890 forced inline ??_G?$pair@QAVTuple@@V?$vector@PAVTuple@@V?$UTCPoolAllocator@$07PAVTuple@@@@@std@@@std@@QAEPAXI@Z no
// Library map and vector members from fgopt.obj, built with LTCG.
#include "tuple.h"
#include "pool.h"
#include <map>
#include <vector>
struct DtorMapSorter { bool operator()(Tuple *, Tuple *) const; };
typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > DtorVec;
template <> __declspec(noinline) void DtorVec::_Tidy();
typedef std::map<Tuple *, DtorVec, DtorMapSorter, UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> > > DtorMap;
template class std::map<Tuple *, DtorVec, DtorMapSorter, UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> > >;
template class std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> >;
