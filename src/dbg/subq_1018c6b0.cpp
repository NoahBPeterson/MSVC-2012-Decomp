// build: ltcg
// Library vector member from dbg.obj.
// The original c2.dll was built with exceptions off in the STL.
// @ 0x1018c6b0 forced 0,2,4,1/3; frame align pad
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <vector>

namespace CodeViewInfo {
struct tagLocalIdAndGlobalIdPair {
    unsigned localId;
    unsigned globalId;
};
} // namespace CodeViewInfo

namespace std {
struct _Loop_vals_t {
    int field_0;
    int field_4;
};

// Kept out of line: the original calls it from resize (through the inlined scalar overload).
template <>
__declspec(noinline)
void _Uninit_def_fill_n<CodeViewInfo::tagLocalIdAndGlobalIdPair *, unsigned,
    UTCPoolAllocator<8, CodeViewInfo::tagLocalIdAndGlobalIdPair>, CodeViewInfo::tagLocalIdAndGlobalIdPair>(
    CodeViewInfo::tagLocalIdAndGlobalIdPair *_First, unsigned _Count,
    _Wrap_alloc<UTCPoolAllocator<8, CodeViewInfo::tagLocalIdAndGlobalIdPair> > &_Al,
    CodeViewInfo::tagLocalIdAndGlobalIdPair *, _Nonscalar_ptr_iterator_tag)
{
    CodeViewInfo::tagLocalIdAndGlobalIdPair *_Next = _First;
    for (; 0 < _Count; --_Count, ++_First)
        _Al.construct(_First);
}

typedef vector<CodeViewInfo::tagLocalIdAndGlobalIdPair,
              UTCPoolAllocator<8, CodeViewInfo::tagLocalIdAndGlobalIdPair> > LocalIdVec;
typedef vector<_Loop_vals_t, allocator<_Loop_vals_t> > LoopVec;

// The erase call in the original went to the _Loop_vals_t vector's body (one COMDAT
// kept by the link), so the call goes through that type.
template <>
void LocalIdVec::resize(size_type _Newsize)
{
    // One size, compared the same way round twice: the original does one cmp for both tests.
    size_type _Oldsize = size();
    if (_Oldsize < _Newsize)
        {   // pad as needed
        _Alty _Alval(this->_Getal());
        _Reserve(_Newsize - size());
        _Uninitialized_default_fill_n(_Mylast, _Newsize - size(), _Alval);
        _Mylast += _Newsize - size();
        }
    else if (_Oldsize > _Newsize)
        reinterpret_cast<LoopVec &>(*this).erase(
            LoopVec::const_iterator((_Loop_vals_t *)this->_Myfirst + _Newsize, 0),
            LoopVec::const_iterator((_Loop_vals_t *)this->_Mylast, 0));
}
}

void (std::LocalIdVec::*g_1018c6b0_p)(unsigned) = &std::LocalIdVec::resize;
