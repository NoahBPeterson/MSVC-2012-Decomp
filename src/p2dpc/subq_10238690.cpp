// Library template member from p2dpc.obj.
#include <regex>

// The DLL imports operator new. It is declared as an import, not as a pointer variable: with the pointer c2 saves ebx
// for `this`, which the original keeps on the stack.
#pragma warning(disable:4483)
extern "C" __declspec(dllimport) void *__cdecl __identifier("??2@YAPAXI@Z")(unsigned);
__forceinline void *__cdecl operator new(unsigned size) throw(std::bad_alloc) { return __identifier("??2@YAPAXI@Z")(size); }

#pragma inline_depth(0)
// @ 0x10238690 exact
template class std::_Builder<const char *, char, std::regex_traits<char> >;
