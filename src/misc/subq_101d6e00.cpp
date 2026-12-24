// build: ltcg
// @ 0x101d6e00 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17
// std::basic_string<char, char_traits<char>, UTCPoolAllocator<8, char> >::append(
//     const basic_string &, size_type, size_type) from misc.obj. The body is the
// library's.
#include <string>
#include "pool.h"

typedef std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<8, char> > String;

// _Xran and _Xlen are calls of their own in the original (folded with those of the
// std::allocator string), and c2 does not take them for calls that never return.
// Going through a plain pointer keeps it from proving that; at run time they throw.
extern void (__cdecl *g_xran_throw)(const char *);
extern void (__cdecl *g_xlen_throw)(const char *);
template <> __declspec(noinline) void String::_Xran() const
{
    g_xran_throw("invalid string position");
}
template <> __declspec(noinline) void String::_Xlen() const
{
    g_xlen_throw("string too long");
}

template String &String::append(const String &, String::size_type, String::size_type);
