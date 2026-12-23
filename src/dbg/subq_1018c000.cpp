// @ 0x1018c000 forced 0,2,4,7,8,9,21,22,5,6,10,11,16,20,3,15,17,19,18/1,12,13,14
// the compare; the original has it at the start of the cold area, before the rebalance blocks.
// The set instantiation alone gives every instruction, and _Xlength_error stays an import call.
// std::_Tree<std::_Tset_traits<unsigned long, std::less<unsigned long>,
//     UTCPoolAllocator<4, unsigned long>, false> >::_Insert_at<std::_Nil> from dbg.obj:
// the set insert rebalance (_Lrotate/_Rrotate) and the too-long check.
#include <xutility>
#include "pool.h"

// "map/set<T> too long": the original's merged string blob, named by its address.
extern const char g_1002793c[];
#define _Xlength_error(x) _Xlength_error(g_1002793c)
#include <set>
#undef _Xlength_error

template class std::set<unsigned long, std::less<unsigned long>, UTCPoolAllocator<4, unsigned long> >;
