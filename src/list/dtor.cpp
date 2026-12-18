// The destructor of LISTER_BUFFER (list.obj).
#include "fleet/list_s050.h"

// The library string's _Tidy is a function of its own in the original (0x101d0ec0): declared here, not defined, so
// the destructor calls it instead of inlining it.
template <> __declspec(noinline) void std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<48, char> >::_Tidy(bool, unsigned int);

// @ 0x101ce3f0 exact
// The compiler's scalar deleting destructor of LISTER_BUFFER (??_GLISTER_BUFFER@@QAEPAXI@Z), made by this `delete`:
// it destroys `text` and returns the buffer. `operator delete` is empty, so the flag is never read.
void ListBufferDelete_use(LISTER_BUFFER *p) { delete p; }
