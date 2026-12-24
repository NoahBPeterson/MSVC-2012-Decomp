// build: /GS /EHs-c- /Zc:wchar_t-
// @ 0x1023c300 forced frame align pad
// std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<8, unsigned short> >::str
// from p2dpc.obj, the wide twin of src/p2dpc/subq_1023c230.cpp.  With /Zc:wchar_t- the element type is the
// library's imported wchar_t streambuf, so its accessors are import-table calls; inline_depth(0) keeps the
// string members out of line and the forceinline dtor still expands to its _Tidy call.
#include <sstream>
#include "pool.h"

#pragma inline_depth(0)

template <> __forceinline
std::basic_string<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<8, unsigned short> >::~basic_string()
{	// destroy the string
    _Tidy(true, 0);
}

template std::basic_string<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<8, unsigned short> >
std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<8, unsigned short> >::str() const;
