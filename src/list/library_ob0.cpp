// build: ltcg /Ob0
// Library container members from list.obj.
#include "fleet/list_s050.h"
#include <set>
#include <map>
#include <string>

// @ 0x10054050 exact
// @ 0x101c0280 exact
// @ 0x101d1010 exact
// @ 0x10240890 exact
typedef std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> > ListerSet;
typedef std::map<tagMOD *, ListerSet, std::less<tagMOD *>, UTCPoolAllocator<8, std::pair<tagMOD *, ListerSet> > > ListerMap;
template class std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> >;
template class std::map<tagMOD *, ListerSet, std::less<tagMOD *>, UTCPoolAllocator<8, std::pair<tagMOD *, ListerSet> > >;
template class std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<48, char> >;
