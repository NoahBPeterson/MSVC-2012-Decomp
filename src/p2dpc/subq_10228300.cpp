// std::_Allocate<_Loop_vals_t> from p2dpc.obj.
// Hand-declared std pieces: the allocation goes through the DLL's operator new
// IAT entry and _Xbad_alloc is imported, as in the original.
#include "imports.h"


namespace std {
struct _Loop_vals_t {
    int _Loop_idx;
    void *_Loop_iter;
};

__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();

template<class _Ty> inline
_Ty *_Allocate(unsigned _Count, _Ty *)
{	// allocate storage for _Count elements of type _Ty
    void *_Ptr = 0;

    if (_Count == 0)
        ;
    else if (((unsigned)(-1) / sizeof (_Ty) < _Count)
        || (_Ptr = imported_new(_Count * sizeof (_Ty))) == 0)
        _Xbad_alloc();	// report no memory

    return ((_Ty *)_Ptr);
}
}

// @ 0x10228300 exact
template std::_Loop_vals_t *std::_Allocate<std::_Loop_vals_t>(unsigned, std::_Loop_vals_t *);
