// @ 0x10229a90 forced conv ?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@ID@Z dead=1
// basic_string<char>(count, ch): the string's cleanup and its assign stay calls in the original.
#include <string>

// The cleanup stays out of line in the original (it is called with (false, 0)).
template <> __declspec(noinline) void std::basic_string<char, std::char_traits<char>,
    std::allocator<char> >::_Tidy(bool, unsigned int);

template class std::basic_string<char, std::char_traits<char>, std::allocator<char> >;
