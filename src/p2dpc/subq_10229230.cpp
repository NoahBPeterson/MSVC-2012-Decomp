// @ 0x10229230 forced frame align pad; inline ??$_Copy_impl@V?$_Vb_iterator@U?$_Wrap_alloc@V?$allocator@I@std@@@std@@@std@@V12@@std@@YI?AV?$_Vb_iterator@U?$_Wrap_alloc@V?$allocator@I@std@@@std@@@0@V10@00@Z#1 no
// Library algorithm from p2dpc.obj: copy on vector<bool> iterators.
#include <vector>
#include <algorithm>

typedef std::_Vb_iterator<std::_Wrap_alloc<std::allocator<unsigned int> > > VbIt;

template VbIt std::copy<VbIt, VbIt>(VbIt, VbIt, VbIt);
