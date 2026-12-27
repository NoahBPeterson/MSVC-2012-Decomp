// @ 0x10237de0 exact
// build: /Oi
// std::_Builder<const char *, char, std::regex_traits<char> >::_Add_char_to_bitmap(char) from p2dpc.obj.
#include <regex>
#include "imports.h"

// The DLL imports the allocator through the operator new IAT entry.
__forceinline void *__cdecl operator new(unsigned size) throw(std::bad_alloc) { return imported_new(size); }

template class std::_Builder<const char *, char, std::regex_traits<char> >;
