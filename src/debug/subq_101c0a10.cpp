// build: /GS /EHs-c-
// @ 0x101c0a10 forced frame align pad
// std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> >::str
// from debug.obj, as the char version in src/p2dpc/subq_1023c230.cpp: every library call stays out of line except
// the temporary string's destructor, which is just its _Tidy call.
#include <sstream>
#include "pool.h"

// The library exports its unsigned short streambuf; the original calls its accessors through the import table.
extern template class __declspec(dllimport) std::basic_streambuf<unsigned short, std::char_traits<unsigned short> >;

#pragma inline_depth(0)

template <> __forceinline
std::basic_string<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> >::~basic_string()
{	// destroy the string
    _Tidy(true, 0);
}

template std::basic_string<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> >
std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> >::str() const;
