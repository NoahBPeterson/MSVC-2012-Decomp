// Library vector members from typeSysBuild.obj.
#include "pool.h"
#include <utility>
#include <vector>

namespace TypeSystem {
// The original's _Uninit_move copies 8 bytes (two 4-byte fields); the members themselves are not known.
struct MergedTR {
    unsigned int field_0;
    unsigned int field_4;
};
}

// @ 0x1012f2a0 exact
template class std::vector<TypeSystem::MergedTR, UTCPoolAllocator<37, TypeSystem::MergedTR> >;
