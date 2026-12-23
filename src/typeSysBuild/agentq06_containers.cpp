// @ 0x101188f0 forced 0,2,3,5,4,1
// @ 0x1012f2d0 forced 0,2,3,5,4,1
// Library vector members from typeSysBuild.obj, instantiated from the compiler's own headers.
#include "pool.h"
#include <vector>

namespace TypeSystem {
struct MergedTR {
    int field_0;
    int field_4;
};
} // namespace TypeSystem

typedef std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > VecK4;
template VecK4::size_type VecK4::_Grow_to(VecK4::size_type) const;

typedef std::vector<TypeSystem::MergedTR, UTCPoolAllocator<37, TypeSystem::MergedTR> > VecMerged37;
template VecMerged37::size_type VecMerged37::_Grow_to(VecMerged37::size_type) const;
