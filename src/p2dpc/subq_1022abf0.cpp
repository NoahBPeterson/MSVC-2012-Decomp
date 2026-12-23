// Library facet deleting destructor from p2dpc.obj.
#include <locale>

// The DLL imports operator delete through its IAT entry.
extern void (__cdecl *g_103fc9b0)(void *);
__forceinline void __cdecl operator delete(void *p) throw() { g_103fc9b0(p); }

#pragma inline_depth(0)
// @ 0x1022abf0 exact
template class std::collate<char>;
