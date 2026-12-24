// build: ltcg
// Library algorithm member from p2dpc.obj: _Copy_backward on vector<bool>
// iterators. The wrapper's call to the tag overload pushes the dead
// _Nonscalar_ptr_iterator_tag argument first; the original's whole-program
// link put it last, and the 4-byte frame pad is the link's alignment decision
// (frame:align=pad). Neither follows from this source alone.
#include <vector>
#include <algorithm>

typedef std::_Vb_iterator<std::_Wrap_alloc<std::allocator<unsigned int> > > VbIt;

// @ 0x10228510 forced conv ??$_Copy_backward@V?$_Vb_iterator@U?$_Wrap_alloc@V?$allocator@I@std@@@std@@@std@@V12@@std@@YI?AV?$_Vb_iterator@U?$_Wrap_alloc@V?$allocator@I@std@@@std@@@0@V10@00@Z params; conv ??$_Copy_backward@V?$_Vb_iterator@U?$_Wrap_alloc@V?$allocator@I@std@@@std@@@std@@V12@@std@@YI?AV?$_Vb_iterator@U?$_Wrap_alloc@V?$allocator@I@std@@@std@@@0@V10@00U_Nonscalar_ptr_iterator_tag@0@@Z params; frame align pad
template VbIt std::_Copy_backward<VbIt, VbIt>(VbIt, VbIt, VbIt);
