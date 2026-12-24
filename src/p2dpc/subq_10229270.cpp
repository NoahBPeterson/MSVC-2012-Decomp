// @ 0x10229270 forced inline ??$_Copy_backward@V?$_Vb_iterator@U?$_Wrap_alloc@V?$allocator@I@std@@@std@@@std@@V12@@std@@YI?AV?$_Vb_iterator@U?$_Wrap_alloc@V?$allocator@I@std@@@std@@@0@V10@00@Z#1 no
// Library algorithm from p2dpc.obj: std::copy_backward on vector<bool> iterators.
// build: ltcg
#include <vector>
#include <algorithm>

std::vector<bool> g_vb_from, g_vb_to;

void copy_back_probe() {
    std::copy_backward(g_vb_from.begin(), g_vb_from.end(), g_vb_to.begin());
}

void (*g_copy_back_probe)() = copy_back_probe;
