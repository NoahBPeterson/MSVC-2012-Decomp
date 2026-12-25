// @ 0x10239e40 forced 0,1,2,3,4,5,6; conv ?_Insert_x@?$vector@_NV?$allocator@_N@std@@@std@@QAEIV?$_Vb_const_iterator@U?$_Wrap_alloc@V?$allocator@I@std@@@std@@@2@I@Z params; conv ?_Xlen@?$vector@_NV?$allocator@_N@std@@@std@@QBEXXZ dead=0; frame align pad+untrained
// std::vector<bool>::_Insert_x from p2dpc.obj.  The original inlines _Vb_iterator::operator+
// and leaves the base operator+= a call, as in erase (subq_1023b280.cpp); _Xlen stays a call,
// as in _Trim (subq_1023abb0.cpp), so its body is kept out of this file.
#include <vector>

typedef std::_Wrap_alloc<std::allocator<unsigned int> > VbAlloc;
typedef std::_Vb_iterator<VbAlloc> VbIt;

template<> void std::vector<bool>::_Xlen() const;

template<> __forceinline VbIt VbIt::operator+(difference_type bits) const
{
    VbIt moved(*this);
    return moved += bits;
}

template class std::vector<bool>;
