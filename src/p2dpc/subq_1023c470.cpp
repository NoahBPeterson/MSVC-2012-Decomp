// build: /GS ltcg
// @ 0x1023c470 forced frame align pad; conv ?_Getcoll@?$_Regex_traits@D@std@@QBEPBV?$collate@D@2@XZ align
#include <regex>

extern "C" {
extern int ___security_cookie;
void __cdecl __security_check_cookie(void *);
}

template class std::basic_regex<char, std::regex_traits<char> >;
