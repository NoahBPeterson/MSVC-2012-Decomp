// @ 0x1023b280 forced frame align pad+untrained
#include <vector>

typedef std::_Wrap_alloc<std::allocator<unsigned int> > VbAlloc;
typedef std::_Vb_const_iterator<VbAlloc> VbConstIt;
typedef std::_Vb_iterator<VbAlloc> VbIt;

// The original keeps _Vb_const_iterator::operator!= out of line ...
template<>
__declspec(noinline) bool VbConstIt::operator!=(const VbConstIt& _Right) const
{
    return (!(*this == _Right));
}

// ... and inlines _Vb_iterator::operator+ (leaving the base operator+= a call).
template<>
__forceinline VbIt VbIt::operator+(difference_type _Off) const
{
    VbIt _Tmp = *this;
    return (_Tmp += _Off);
}

template class std::vector<bool, std::allocator<bool> >;
