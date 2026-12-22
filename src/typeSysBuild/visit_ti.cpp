#include "pool.h"
#include <unordered_map>
namespace TypeSystem {
enum TIDependencyFlags { ClearIndex = 1 };
typedef std::unordered_map<unsigned, unsigned long, std::hash<unsigned>,
    std::equal_to<unsigned>, UTCPoolAllocator<36, std::pair<unsigned, unsigned long> > > IndexMap;
class TIMappingVisitor {
    IndexMap *mapping;
public:
    void VisitTI(unsigned long &, TIDependencyFlags);
};

// @ 0x10131710 open 36% inline: inlining lower_bound and _Hashval with reg __Where$1 ecx and block order recovers all but the iterator store to the flags slot before loading second.
void TIMappingVisitor::VisitTI(unsigned long &index, TIDependencyFlags flags)
{
    if (flags & ClearIndex)
        index = 0;
    else if (index >= 0x1000) {
        IndexMap::iterator it = mapping->find(index);
        index = it->second;
    }
}
}
