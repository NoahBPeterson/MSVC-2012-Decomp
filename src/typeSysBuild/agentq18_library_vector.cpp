// build: ltcg
// Library vector members from typeSysBuild.obj.
#include "pool.h"
#include <vector>

namespace TypeSystem {
struct OriginalTR {
    int field_0;
    int field_4;
};
struct Vftable;
}

// @ 0x1012f300 forced inline ?_Xlen@?$vector@UOriginalTR@TypeSystem@@V?$UTCPoolAllocator@$0CG@UOriginalTR@TypeSystem@@@@@std@@IBEXXZ no; frame align pad
// @ 0x1012fbe0 forced inline ?_Xlen@?$vector@IV?$UTCPoolAllocator@$0CG@I@@@std@@IBEXXZ no; frame align pad
// @ 0x10134da0 forced inline ?_Xlen@?$vector@PAUVftable@TypeSystem@@V?$UTCPoolAllocator@$0CC@PAUVftable@TypeSystem@@@@@std@@IBEXXZ no; frame align pad
typedef std::vector<TypeSystem::OriginalTR, UTCPoolAllocator<38, TypeSystem::OriginalTR> > Vtr;
typedef std::vector<unsigned int, UTCPoolAllocator<38, unsigned int> > Vui;
typedef std::vector<TypeSystem::Vftable *, UTCPoolAllocator<34, TypeSystem::Vftable *> > Vvf;
template void Vtr::push_back(const TypeSystem::OriginalTR &);
template void Vtr::_Reserve(unsigned int);
template void Vui::push_back(const unsigned int &);
template void Vui::_Reserve(unsigned int);
template void Vvf::push_back(TypeSystem::Vftable *const &);
template void Vvf::_Reserve(unsigned int);
