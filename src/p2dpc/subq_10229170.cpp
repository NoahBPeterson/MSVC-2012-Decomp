// build: ltcg
// _Uninit_def_fill_n for _Loop_vals_t elements, from p2dpc.obj.
// The original c2.dll was built with exceptions off in the STL (_TRY_BEGIN is a plain block).
#define _HAS_EXCEPTIONS 0
#include <memory>

namespace std {
// Element of the loop-value vector (loops.h): 8 bytes, trivially copyable.
struct _Loop_vals_t {
    int field_0;
    int field_4;
};

// Kept out of line: the original calls it from _Uninit_def_fill_n.
template <>
__declspec(noinline)
void allocator<_Loop_vals_t>::construct(_Loop_vals_t *_Ptr)
{
    ::new ((void *)_Ptr) _Loop_vals_t();
}
}

// @ 0x10229170 exact
template void std::_Uninit_def_fill_n<std::_Loop_vals_t *, unsigned int,
    std::allocator<std::_Loop_vals_t>, std::_Loop_vals_t>(std::_Loop_vals_t *, unsigned int,
    std::_Wrap_alloc<std::allocator<std::_Loop_vals_t> > &, std::_Loop_vals_t *,
    std::_Nonscalar_ptr_iterator_tag);
