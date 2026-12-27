// @ 0x10238160 forced frame align pad
// std::_Builder<const char *, char, std::regex_traits<char> >::_Add_rep from p2dpc.obj.
#include <regex>
#include "imports.h"

// operator new goes through the DLL's IAT entry, as the original does.
__forceinline void *__cdecl operator new(unsigned size) { return imported_new(size); }

template void std::_Builder<const char *, char, std::regex_traits<char> >::_Add_rep(int, int, bool);
