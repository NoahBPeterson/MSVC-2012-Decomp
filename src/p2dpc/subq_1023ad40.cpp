// build: ltcg
// std::basic_string<char>::assign(unsigned, char) from p2dpc.obj: an LTCG
// constant-argument clone for count 1 (the count argument is never read).
#include <string>

// Both callees stay calls in the original. _Grow's trim argument is false at
// every call, and the original _Grow never reads it: the whole-program link
// drops it and leaves `push ecx` at the call (conv dead=2 in the marker).
template <> __declspec(noinline) bool std::basic_string<char, std::char_traits<char>,
    std::allocator<char> >::_Grow(unsigned int, bool);

template <> __declspec(noinline) void std::basic_string<char, std::char_traits<char>,
    std::allocator<char> >::_Chassign(unsigned int, unsigned int, char);

// @ 0x1023ad40 forced conv ?_Grow@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE_NI_N@Z dead=2
template <> std::basic_string<char, std::char_traits<char>, std::allocator<char> >&
std::basic_string<char, std::char_traits<char>, std::allocator<char> >::assign(
    unsigned int, char _Ch)
{
    // count is always 1 at the single call site, so it is not read
    if (_Grow(1))
    {   // make room and assign new stuff
        _Chassign(0, 1, _Ch);
        _Eos(1);
    }
    return *this;
}

template class std::basic_string<char, std::char_traits<char>, std::allocator<char> >;

// keeps the clone in the object
std::string& (std::string::*g_assign_ptr)(unsigned int, char) = &std::string::assign;
