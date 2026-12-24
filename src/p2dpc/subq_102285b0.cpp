// @ 0x102285b0 forced conv ??$_Copy_impl@V?$_Vb_iterator@U?$_Wrap_alloc@V?$allocator@I@std@@@std@@@std@@V12@@std@@YI?AV?$_Vb_iterator@U?$_Wrap_alloc@V?$allocator@I@std@@@std@@@0@V10@00@Z params; conv ??$_Copy_impl@V?$_Vb_iterator@U?$_Wrap_alloc@V?$allocator@I@std@@@std@@@std@@V12@@std@@YI?AV?$_Vb_iterator@U?$_Wrap_alloc@V?$allocator@I@std@@@std@@@0@V10@00U_Nonscalar_ptr_iterator_tag@0@@Z params; frame align pad
// std::_Copy_impl<_Vb_iterator<_Wrap_alloc<allocator<unsigned int> > >,
//                 _Vb_iterator<_Wrap_alloc<allocator<unsigned int> > > >
// from the vector<bool> code paths used by <regex>.
#include <vector>

typedef std::_Vb_iterator<std::_Wrap_alloc<std::allocator<unsigned int> > > VbIt;

template VbIt std::_Copy_impl<VbIt, VbIt>(VbIt, VbIt, VbIt);
