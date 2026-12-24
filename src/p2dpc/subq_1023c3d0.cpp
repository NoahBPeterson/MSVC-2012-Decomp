// @ 0x1023c3d0 forced frame align pad; inline ??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ#1 no
// build: /GS ltcg /EHs-c-
// std::sub_match<const char *>::str() from p2dpc.obj: the header's own body,
// matched ? string_type(first, second) : string_type(). The empty string's
// constructor stays a call in the original.
#include <regex>

template std::basic_string<char, std::char_traits<char>, std::allocator<char> >
std::sub_match<const char *>::str() const;
