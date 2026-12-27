// build: ltcg /Zc:wchar_t-
// @ 0x101bd240 exact
// Scalar deleting destructor of basic_stringstream<unsigned short,
// char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> >.
#include <sstream>
#include "pool.h"
#include "imports.h"

// The DLL imports the deallocator through the operator delete IAT entry;
// forwarding through the pointer keeps that indirect call.

__forceinline void __cdecl operator delete(void *p) throw() { imported_delete(p); }

template class std::basic_stringstream<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> >;
