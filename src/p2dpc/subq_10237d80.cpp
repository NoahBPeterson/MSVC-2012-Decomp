// Library template members from p2dpc.obj.
#include <regex>
#include "imports.h"

// The DLL imports the allocator through the operator new IAT entry.
__forceinline void *__cdecl operator new(unsigned size) throw(std::bad_alloc) { return imported_new(size); }

// @ 0x10237d80 exact
template class std::_Builder<const char *, char, std::regex_traits<char> >;
