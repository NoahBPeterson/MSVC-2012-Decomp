// build: ltcg
// Library stream deleting destructor from p2dpc.obj.
#include <sstream>
#include "pool.h"
#include "imports.h"

// The DLL imports operator delete through its IAT entry.
__forceinline void __cdecl operator delete(void *p) throw() { imported_delete(p); }

#pragma inline_depth(0)
// @ 0x1022ab90 exact
template class std::basic_stringstream<char, std::char_traits<char>, UTCPoolAllocator<8, char> >;
