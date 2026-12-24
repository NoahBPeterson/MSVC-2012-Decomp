// build: ltcg
// @ 0x101019b0 forced 0,2,3,4,5,1
// std::char_traits<char>::length from debug.obj (strlen inlined into the header body).
#include <string.h>
#pragma intrinsic(strlen)
namespace std {
template<class T> struct char_traits;

template<>
struct char_traits<char> {
    typedef char char_type;
    static unsigned int __cdecl length(const char_type *s);
};

unsigned int char_traits<char>::length(const char_type *s)
{
    return *s == 0 ? 0 : strlen(s);
}
} // namespace std
