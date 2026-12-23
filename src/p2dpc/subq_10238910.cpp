// Library template members from p2dpc.obj.
#include <regex>

// The DLL imports the allocator through the operator new IAT entry.
extern void *(__cdecl *g_103fc9c8)(unsigned);
__forceinline void *__cdecl operator new(unsigned size) throw(std::bad_alloc) { return g_103fc9c8(size); }

#pragma inline_depth(0)
// @ 0x10238910 exact
template class std::basic_regex<char, std::regex_traits<char> >;
