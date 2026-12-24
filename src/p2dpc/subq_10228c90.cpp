// @ 0x10228c90 open 98% other: _Cap is set by a plain setne (original zeroes eax first) and three sub_match addresses name their two registers the other way round; swap lines fix two of the three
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

// The only caller is _Regex_search, which always passes false: the whole-program
// build stores the constant and leaves the argument dead.
__declspec(noinline) bool match_first(Matcher &_Mx, MatchResults *_Matches)
{
    return _Mx._Match(_Matches, false);
}

template bool Matcher::_Match<UTCPoolAllocator<8, std::sub_match<const char *> > >(MatchResults *, bool);
