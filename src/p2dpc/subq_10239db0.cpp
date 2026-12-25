// @ 0x10239db0 forced conv ?_Insert_n@?$vector@_NV?$allocator@_N@std@@@std@@QAE?AV?$_Vb_iterator@U?$_Wrap_alloc@V?$allocator@I@std@@@std@@@2@V?$_Vb_const_iterator@U?$_Wrap_alloc@V?$allocator@I@std@@@std@@@2@IAB_N@Z params; conv ?_Insert_x@?$vector@_NV?$allocator@_N@std@@@std@@QAEIV?$_Vb_const_iterator@U?$_Wrap_alloc@V?$allocator@I@std@@@std@@@2@I@Z params; frame align pad+untrained
// std::vector<bool>::_Insert_n from p2dpc.obj.  The original inlines _Vb_iterator::operator+
// and leaves the base operator+= a call, as in erase (subq_1023b280.cpp).
#include <vector>

typedef std::_Wrap_alloc<std::allocator<unsigned int> > VbAlloc;
typedef std::_Vb_iterator<VbAlloc> VbIt;

template<> __forceinline VbIt VbIt::operator+(difference_type bits) const
{
    VbIt moved(*this);
    return moved += bits;   // returns a copy: `return moved;` builds the result in place, which _Insert_n does not have
}

template class std::vector<bool>;
