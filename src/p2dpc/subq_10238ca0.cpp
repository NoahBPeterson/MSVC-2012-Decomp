// @ 0x10238ca0 forced 0,1,2,5,6,7,8,9,10,14,16,17,18,19,11,12,13,15,3,4; shrinkwrap off; counts entry=1000 bi@5.0=0:0:0 fill; speed off
// std::_Parser<const char *, char, std::regex_traits<char> >::_ClassRanges from p2dpc.obj.
#include <regex>

typedef std::_Parser<const char *, char, std::regex_traits<char> > Parser;

// The body of <regex>, written out so that a guessed profile can be forced on it: with one, c2 inlines only what is
// __forceinline, and the original has the error calls and the test of the flag in place.
template <> __forceinline void Parser::_Error(std::regex_constants::error_type code)
{
    std::_Xregex_error(code);
}

template <> void Parser::_ClassRanges()
{
    using namespace std;
    _Prs_ret ret;
    for (;;) {
        if ((ret = _ClassAtom()) == _Prs_none)
            return;
        else if (ret == _Prs_set)
            ;
        else if (_Val == 0 && !(_L_flags & _L_bzr_chr))
            _Error(regex_constants::error_escape);
        else if (_Mchar == _Meta_dash) {
            _Next();
            char first = (char)_Val;
            if ((ret = _ClassAtom()) == _Prs_none) {
                _Nfa._Add_char_to_class((char)_Val);
                _Nfa._Add_char_to_class(_Meta_dash);
                return;
            } else if (ret == _Prs_set) {
                _Error(regex_constants::error_range);
            } else if ((int)_Flags & (int)regex_constants::collate) {
                _Val = _Traits.translate((char)_Val);
                first = _Traits.translate(first);
            }
            if (_Val < first)
                _Error(regex_constants::error_range);
            _Nfa._Add_range(first, (char)_Val);
        } else
            _Nfa._Add_char_to_class((char)_Val);
    }
}
