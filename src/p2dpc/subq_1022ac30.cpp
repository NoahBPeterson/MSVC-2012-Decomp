// std::_Node_if deleting destructor (p2dpc.obj).
#include <regex>
#include "imports.h"

// The DLL imports operator delete through its IAT entry.
__forceinline void __cdecl operator delete(void *p) throw() { imported_delete(p); }

#pragma inline_depth(0)
// @ 0x1022ac30 exact
void subq_1022ac30_probe(std::_Node_endif *end)
{
    std::_Node_if *p = new std::_Node_if(end);
    delete p;
}
