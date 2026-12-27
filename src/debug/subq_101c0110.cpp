// build: ltcg
// std::basic_string<char>::_Tidy from debug.obj.
#include <string>
#include "imports.h"

// The DLL imports operator delete through its IAT entry.
__forceinline void __cdecl operator delete(void *p) throw() { imported_delete(p); }

// @ 0x101c0110 exact
template class std::basic_string<char, std::char_traits<char>, std::allocator<char> >;
