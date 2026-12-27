// build: ltcg /Oi /GS /EHs-c-
// std::_Builder<const char *, char, std::regex_traits<char> >::_Add_equiv from p2dpc.obj.
#include <regex>
#include "imports.h"

// The DLL imports the allocator through the operator new IAT entry.
__forceinline void *__cdecl operator new(unsigned size) throw(std::bad_alloc) { return imported_new(size); }

// @ 0x10237f40 forced frame align pad; inline ??$transform_primary@PBD@?$_Regex_traits@D@std@@QBE?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@PBD0@Z no; inline ??$transform_primary@PAD@?$_Regex_traits@D@std@@QBE?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@PAD0@Z no; inline ??$?8DU?$char_traits@D@std@@V?$allocator@D@1@@std@@YI_NABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@0@0@Z no
template class std::_Builder<const char *, char, std::regex_traits<char> >;
