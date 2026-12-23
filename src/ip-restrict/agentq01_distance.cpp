// Library tree member from ip-restrict.obj.
#include <map>
#include <iterator>

namespace InterProceduralRestrictAnalysis { class RestrictnessNode; }

typedef std::map<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *> SymbolMap;

// The number of entries between two positions in a map.
// @ 0x10136e40 open 76% inline: with /Ob1 operator!= is inlined, with /Ob0 the operator++ wrapper is not
unsigned CountEntries(SymbolMap::const_iterator first, SymbolMap::const_iterator last)
{
    unsigned count = 0;
    std::_Distance(first, last, count);
    return count;
}
