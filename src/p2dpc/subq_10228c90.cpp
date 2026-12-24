// @ 0x10228c90 exact
// std::_Matcher<const char *, char, std::regex_traits<char>, const char *>::
// _Match for match_results held in the compiler's pool allocator, from p2dpc.obj.
// build: ltcg
#include "pool.h"
#include <regex>

typedef std::_Matcher<const char *, char, std::regex_traits<char>, const char *> Matcher;
typedef std::match_results<const char *, UTCPoolAllocator<8, std::sub_match<const char *> > > MatchResults;

namespace std {
// The original calls the bit reference's conversion instead of inlining it.
template<> _Vb_reference<_Wrap_alloc<allocator<unsigned int> > >::operator bool() const;
}

// Matches the whole pattern from _First, and copies the groups found to the caller's results. Written out here, as the
// template of <regex> gives the flag below another way.
namespace std {
template<> template<> bool Matcher::_Match<UTCPoolAllocator<8, std::sub_match<const char *> > >(
    MatchResults *out, bool full)
{
    _Begin = _First;
    _Tgt_state._Cur = _First;
    _Tgt_state._Grp_valid.resize(_Ncap);
    _Tgt_state._Grps.resize(_Ncap);
    // Whether groups are wanted. The original makes the flag as an int (xor eax, eax; setne al) before it stores the
    // byte; the assertion keeps the two apart.
    int cap = out != 0;
    __assume(cap >= 0);
    reinterpret_cast<char &>(_Cap) = (char)cap;
    _Full = full;
    _Max_complexity_count = _REGEX_MAX_COMPLEXITY_COUNT;
    _Max_stack_count = _REGEX_MAX_STACK_COUNT;
    _Matched = false;
    if (_Match_pat(_Rep))
        ;
    else if ((_Mflags & regex_constants::_Match_partial) != 0 && _Tgt_state._Cur == _End && _First != _End) {
        _Res = _Tgt_state;
        _Matched = true;
    } else
        return false;
    if (out) {
        out->_Resize(_Ncap);
        for (int i = 0; i < _Ncap; ++i) {
            if (_Res._Grp_valid[i]) {
                out->_At(i).matched = true;
                out->_At(i).first = _Res._Grps[i]._Begin;
                out->_At(i).second = _Res._Grps[i]._End;
            } else {
                out->_At(i).matched = false;
                out->_At(i).first = _End;
                out->_At(i).second = _End;
            }
        }

        out->_Org = _Begin;
        out->_Pfx().matched = true;
        out->_Pfx().first = _Begin;
        out->_Pfx().second = out->_At(0).first;
        out->_Sfx().matched = true;
        out->_Sfx().first = out->_At(0).second;
        out->_Sfx().second = _End;
        out->_Null().first = _End;
        out->_Null().second = _End;
        out->_Ready = true;
    }
    return true;
}
}

// The only caller is _Regex_search, which always passes false: the whole-program
// build stores the constant and leaves the argument dead.
__declspec(noinline) bool match_first(Matcher &_Mx, MatchResults *_Matches)
{
    return _Mx._Match(_Matches, false);
}

