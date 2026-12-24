// build: /GS /EHs-c-
// @ 0x10228b50 forced conv ??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@ID@Z dead=1; frame align pad; inline ??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ no; inline ??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@ID@Z no
// std::_Lookup_equiv<char, std::regex_traits<char> > from the compiler's own <regex>.
#include <regex>

typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > Name;

// These stay calls in the original, so they are declared here without a body. The constructor for (count, ch) is not
// among them: with only a declaration of it, /GS keeps a copy of the argument `_Ch` in the frame too, which the
// original does not.
template <> void Name::_Tidy(bool, unsigned);
template <> Name &Name::assign(const char *, unsigned);
template <> Name::iterator Name::end();
template <> Name &Name::operator=(Name &&);
template <> bool std::operator==(const Name &, const Name &);
template <> template <> Name std::_Regex_traits<char>::transform_primary(Name::iterator, Name::iterator) const;

template bool std::_Lookup_equiv<char, std::regex_traits<char> >(
    char, const std::_Sequence<char> *, const std::regex_traits<char> &);
