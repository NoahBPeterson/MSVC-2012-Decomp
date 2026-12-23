// build: ltcg
// @ 0x101ce1b0 forced frame align pad
// @ 0x101ce220 exact
// @ 0x101d0d50 exact
// @ 0x101d0d60 exact
// @ 0x101d0e20 exact
// Library container members from list.obj.
#include "fleet/list_s050.h"
#include <set>
#include <map>
#include <string>

typedef std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> > ListerSet;
typedef std::map<tagMOD *, ListerSet, std::less<tagMOD *>, UTCPoolAllocator<8, std::pair<tagMOD *, ListerSet> > > ListerMap;
template class std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> >;
template class std::map<tagMOD *, ListerSet, std::less<tagMOD *>, UTCPoolAllocator<8, std::pair<tagMOD *, ListerSet> > >;
template class std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<48, char> >;
