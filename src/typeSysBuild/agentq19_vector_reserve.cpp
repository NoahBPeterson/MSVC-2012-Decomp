// build: ltcg
// std::vector<TypeSystem::MergedTR, UTCPoolAllocator<0x25, ...>> from the compiler's own headers.
// The link specializes _Reserve for the constant 1 that push_back passes.
#include <vector>
#include "pool.h"

namespace TypeSystem {
// 8 bytes; only the size matters to the vector's pointer arithmetic.
struct MergedTR {
    void *field_0;
    void *field_4;
};
} // namespace TypeSystem

unsigned long type_sys_build_sink;

// @ 0x1018f550 forced frame align pad; inline ?_Xlen@?$vector@UMergedTR@TypeSystem@@V?$UTCPoolAllocator@$0CF@UMergedTR@TypeSystem@@@@@std@@IBEXXZ#1 no
void reserve_mergedtr(std::vector<TypeSystem::MergedTR, UTCPoolAllocator<0x25, TypeSystem::MergedTR> > *v,
                      TypeSystem::MergedTR x)
{
    v->push_back(x);
    type_sys_build_sink = v->size();
}
