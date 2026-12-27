#include <map>
#include "pool.h"

struct DPCState {
    char field_0[0x48];
    unsigned maxSymbol;
};

extern "C" DPCState *__fastcall sub_102342d0();
__declspec(noreturn) void __fastcall assert(const unsigned short *, int);

namespace DebugInfoClasses {

typedef std::map<unsigned, long, std::less<unsigned>,
                 UTCPoolAllocator<8, std::pair<unsigned, long> > > SymTagMap;

} // namespace DebugInfoClasses

typedef DebugInfoClasses::SymTagMap::const_iterator TagIterator;
template <> __declspec(noinline) bool TagIterator::operator!=(const TagIterator &other) const
{
    return !(*this == other);
}

namespace DebugInfoClasses {

class CDPCDbgInfoGenerator {
    char field_0[0x4c];
    SymTagMap *symTags;
    SymTagMap *sourceTags;
    void AddSymTagMapping(unsigned, long);
};

// @ 0x1023deb0 exact
void CDPCDbgInfoGenerator::AddSymTagMapping(unsigned symbol, long tag)
{
    if (!(symbol <= sub_102342d0()->maxSymbol && sourceTags->find(symbol) != sourceTags->end()))
        assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2dpc.h", 1188);
    symTags->insert(std::make_pair(symbol, tag));
}

} // namespace DebugInfoClasses
