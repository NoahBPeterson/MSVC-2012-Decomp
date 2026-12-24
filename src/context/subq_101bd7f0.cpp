// build: ltcg /Ob0 /Zc:wchar_t-
// std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short>>
// member from context.obj.
//
// Hand-declared because the original's basic_stringbuf comes from an older
// STL revision: the state bits differ (allocated 1, constant 2, noread 4,
// append 8) and _Seekhigh/_Mystate sit at 0x38/0x3c, right after the
// basic_streambuf base. The body is the shipped <sstream> overflow logic.
#include <streambuf>
#include <stdlib.h>
#include "pool.h"

void *p2malloc(unsigned);

namespace std {
template<class _Elem, class _Traits, class _Alloc>
class basic_stringbuf : public basic_streambuf<_Elem, _Traits> {
protected:
    typedef typename _Traits::int_type int_type;
    virtual int_type overflow(int_type _Meta);
    _Elem *_Seekhigh;
    int _Mystate;
};
} // namespace std

// @ 0x101bd7f0 exact
unsigned short std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> >::overflow(unsigned short _Meta)
{
    typedef char_traits<unsigned short> _Traits;
    if (_Mystate & 2) // _Constant
        return 0xffff;
    unsigned short _Eof = 0xffff;
    // _Traits::eq_int_type(_Traits::eof(), _Meta): the element and its int_type are one type,
    // so the original's eq_int_type was folded into eq (identical code).
    if (_Traits::eq(_Eof, _Meta))
        return _Traits::not_eof(_Meta);

    if (_Mystate & 8 // _Append
        && pptr() != 0 && pptr() < _Seekhigh)
        setp(pbase(), _Seekhigh, epptr());

    if (pptr() != 0 && pptr() < epptr()) {
        *_Pninc() = _Meta;
        return _Meta;
    }

    size_t _Oldsize = pptr() == 0 ? 0 : epptr() - eback();
    size_t _Newsize = _Oldsize;
    size_t _Inc = _Newsize / 2 < 0x20 ? 0x20 : _Newsize / 2;

    while (0 < _Inc && 0x7fffffff - _Inc < _Newsize)
        _Inc /= 2;
    if (_Inc == 0)
        return 0xffff;

    _Newsize += _Inc;
    unsigned short *_Newptr = (unsigned short *)p2malloc((unsigned)(_Newsize * sizeof(unsigned short))); // _Al.allocate(_Newsize)
    unsigned short *_Oldptr = eback();

    if (0 < _Oldsize)
        _Traits::copy(_Newptr, _Oldptr, _Oldsize);

    if (_Oldsize == 0) {
        _Seekhigh = _Newptr;
        setp(_Newptr, _Newptr + _Newsize);
        if (_Mystate & 4) // _Noread
            setg(_Newptr, 0, _Newptr);
        else
            setg(_Newptr, _Newptr, _Newptr + 1);
    } else {
        _Seekhigh = _Newptr + (_Seekhigh - _Oldptr);
        setp(_Newptr + (pbase() - _Oldptr), _Newptr + (pptr() - _Oldptr),
             _Newptr + _Newsize);
        if (_Mystate & 4) // _Noread
            setg(_Newptr, 0, _Newptr);
        else
            setg(_Newptr, _Newptr + (gptr() - _Oldptr), pptr() + 1);
    }
    if (_Mystate & 1) // _Allocated
        free(_Oldptr); // _Al.deallocate(_Oldptr, _Oldsize)
    _Mystate |= 1;
    *_Pninc() = _Meta;
    return _Meta;
}
