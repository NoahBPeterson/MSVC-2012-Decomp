// Library facet deleting destructor from p2dpc.obj.
#include <locale>
#include "imports.h"

// The DLL imports operator delete through its IAT entry.
__forceinline void __cdecl operator delete(void *p) throw() { imported_delete(p); }

#pragma inline_depth(0)
// @ 0x1022abf0 exact
template class std::collate<char>;
