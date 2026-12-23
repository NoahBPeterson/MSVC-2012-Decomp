// Library template members from p2dpc.obj.
// The original c2.dll was built with exceptions off in the STL (_TRY_BEGIN is a plain block).
#define _HAS_EXCEPTIONS 0
#include <vector>

namespace std {
// Element of the loop-value vector (loops.h): 8 bytes, trivially copyable.
struct _Loop_vals_t {
    int field_0;
    int field_4;
};

// Kept out of line: the original calls it from _Reallocate.
template <>
__declspec(noinline)
_Loop_vals_t *_Uninit_move(_Loop_vals_t *_First, _Loop_vals_t *_Last, _Loop_vals_t *_Dest,
    _Wrap_alloc<allocator<_Loop_vals_t> > &_Al,
    _Loop_vals_t *, _Nonscalar_ptr_iterator_tag)
{
    _Loop_vals_t *_Next = _Dest;
    for (; _First != _Last; ++_Dest, ++_First)
        _Al.construct(_Dest, (_Loop_vals_t &&)*_First);
    return _Dest;
}

// @ 0x1023a570 open 89% other: _Uninit_move is kept out of line by an explicit noinline specialization, but the original headers had _Container_base0::_Orphan_all out of line (its imported call cannot come from these headers), the dead _Allocate hint is not dropped without whole-program inlining (extra xor edx), and the empty-allocator/null-tag argument slots differ
// The 17.00.61030 headers had _Reallocate call _Uninit_move directly (there was no _Umove wrapper).
template <>
void vector<_Loop_vals_t, allocator<_Loop_vals_t> >::_Reallocate(size_type _Count)
{
    pointer _Ptr = this->_Getal().allocate(_Count);

    _Uninit_move(this->_Myfirst, this->_Mylast, _Ptr, this->_Getal(),
        _Val_type(this->_Myfirst), _Ptr_cat(this->_Myfirst, _Ptr));

    size_type _Size = size();
    if (this->_Myfirst != pointer())
    {
        _Destroy(this->_Myfirst, this->_Mylast);
        this->_Getal().deallocate(this->_Myfirst, this->_Myend - this->_Myfirst);
    }

    this->_Orphan_all();
    this->_Myend = _Ptr + _Count;
    this->_Mylast = _Ptr + _Size;
    this->_Myfirst = _Ptr;
}
}

// The rest of the vector is instantiated too: _Reserve calls the specialization above.
template class std::vector<std::_Loop_vals_t, std::allocator<std::_Loop_vals_t> >;
