// @ 0x10238a40 forced copyprop L11#5 off; order 6 4 < 1
// std::_Parser<const char *, char, std::regex_traits<char> >::_CharacterEscape from p2dpc.obj.
// The original keeps these helpers out of line.
#include <regex>

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
static __forceinline int ControlOf(int c, int n) { __assume(n != 0); return c % n; }
static __forceinline int div2(int c, int n) { __assume(n > 0); int r = c % n; __assume(c != 0x1000); return r; }
typedef std::_Parser<const char *, char, std::regex_traits<char> > Parser;

template <> __declspec(noinline) bool Parser::_Do_ffn(char);
template <> __declspec(noinline) bool Parser::_Do_ffnx(char);
template <> __declspec(noinline) bool Parser::_OctalDigits();

// The body of <regex>. Only the divisor is a variable here: the original divides (idiv) where a constant 32 gives an and.
template <> bool Parser::_CharacterEscape()
{
    using namespace std;
    if (_L_flags & _L_esc_ffn && _Do_ffn(_Char) || _L_flags & _L_esc_ffnx && _Do_ffnx(_Char))
        _Next();
    else if (_Char == _Esc_ctrl && (_L_flags & _L_esc_ctrl)) {
        _Next();
        if (!_Traits.isctype(_Char, regex_traits<char>::_Ch_alpha))
            _Error(regex_constants::error_escape);
        int controls = 32;
        __assume(controls != 0);
        _Val = (char)(_Char % controls);
        _Next();
    } else if (_Char == _Esc_hex && (_L_flags & _L_esc_hex)) {
        _Next();
        _HexDigits(2);
    } else if (_Char == _Esc_uni && (_L_flags & _L_esc_uni)) {
        _Next();
        _HexDigits(4);
    } else if ((_L_flags & _L_esc_oct) && _OctalDigits()) {
        if (_Val == 0)
            _Error(regex_constants::error_escape);
    } else
        return _IdentityEscape();

    if (_Val < (int)(numeric_limits<char>::min)() || (int)(numeric_limits<char>::max)() < _Val)
        _Error(regex_constants::error_escape);
    return true;
}
