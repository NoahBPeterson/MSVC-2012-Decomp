// build: ltcg
#include <regex>
#include "imports.h"

// The DLL imports operator new through its IAT entry.
__forceinline void *__cdecl operator new(unsigned size) throw(std::bad_alloc) { return imported_new(size); }

// @ 0x10229710 exact
void use_builder()
{
    std::regex_traits<char> traits;
    std::_Builder<const char *, char, std::regex_traits<char> > b(traits, std::regex_constants::ECMAScript);
    b._End_pattern();
}
