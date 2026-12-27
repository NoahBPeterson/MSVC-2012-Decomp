// build: /GS ltcg /EHs-c-
// @ 0x10239840 forced frame align pad
// std::collate<char>::_Getcat from p2dpc.obj.
#include <locale>
#include <string>
#include "imports.h"

// The DLL imports the allocator through the operator new IAT entry.
__forceinline void *__cdecl operator new(unsigned size) throw(std::bad_alloc) { return imported_new(size); }

template class std::collate<char>;
