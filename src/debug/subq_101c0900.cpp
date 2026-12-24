// build: ltcg
// @ 0x101c0900 exact
// std::char_traits<unsigned short>::length, hand-declared (as in src/context/char_traits.cpp) so that the body is
// emitted under the exact name. The library's own text: an empty string is tested for first, then wcslen.
#include <string.h>
#pragma intrinsic(wcslen)
namespace std {
template <class _Elem> struct char_traits;
template <> struct char_traits<unsigned short> {
    typedef unsigned short _Elem;
    static unsigned int __cdecl length(const _Elem *_First);
};
}
unsigned int __cdecl std::char_traits<unsigned short>::length(const unsigned short *_First) {
    return *_First == 0 ? 0 : wcslen((const wchar_t *)_First);
}
