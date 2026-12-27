// @ 0x10239700 exact
// Library template members from p2dpc.obj.
#include <regex>
#include "imports.h"

// The DLL imports the allocator through the operator new IAT entry.
__forceinline void *__cdecl operator new(unsigned size) throw(std::bad_alloc) { return imported_new(size); }

#pragma inline_depth(0)
template class std::basic_regex<char, std::regex_traits<char> >;
