// Library template member from p2dpc.obj: std::basic_stringbuf::_Init.
// The shipped <sstream> _Init takes the private _Strstate enum and then sets up
// the character buffer; the original took a plain int and only did the two
// stores below, so the class is declared by hand with the original layout.
#include <string>
#include <streambuf>
#include "pool.h"

namespace std {
    template <class _Elem, class _Traits, class _Alloc>
    class basic_stringbuf : public basic_streambuf<_Elem, _Traits> {
    protected:
        void _Init(const _Elem *_Ptr, unsigned int _Count, int _State);

        _Elem *_Seekhigh;   // 0x38
        int _Mystate;       // 0x3c

    private:
        basic_string<_Elem, _Traits, _Alloc> _Mystr;
    };
}

// @ 0x10239bf0 exact
template <class _Elem, class _Traits, class _Alloc>
void std::basic_stringbuf<_Elem, _Traits, _Alloc>::_Init(
    const _Elem *_Ptr, unsigned int _Count, int _State)
{
    _Seekhigh = 0;
    _Mystate = _State;
}

template void std::basic_stringbuf<unsigned short,
    std::char_traits<unsigned short>, UTCPoolAllocator<8, unsigned short> >::_Init(
        const unsigned short *, unsigned int, int);
