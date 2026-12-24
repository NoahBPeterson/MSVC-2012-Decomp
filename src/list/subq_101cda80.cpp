// @ 0x101cda80 forced frame align pad; reg t262 ecx
// Library container members from list.obj.
#include "fleet/list_s050.h"
#include <set>

// The original keeps _Min and _Max out of line; their COMDATs were folded with
// the unsigned long tree's, whose name survived.
typedef std::_Tree_node<LISTER_BUFFER *, void *> *ListerNodePtr;
template <> __declspec(noinline) ListerNodePtr
std::_Tree_val<std::_Tree_simple_types<LISTER_BUFFER *> >::_Min(ListerNodePtr);
template <> __declspec(noinline) ListerNodePtr
std::_Tree_val<std::_Tree_simple_types<LISTER_BUFFER *> >::_Max(ListerNodePtr);

template class std::set<unsigned long, std::less<unsigned long>, UTCPoolAllocator<8, unsigned long> >;
template class std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> >;
