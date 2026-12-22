// build: ltcg /Zc:wchar_t-
// Library string members from debug.obj.
#include <sstream>
#include "pool.h"

// @ 0x101bff80 exact
// @ 0x101c00d0 exact
// @ 0x101c03b0 exact
// @ 0x101c08a0 exact
// @ 0x101c0ae0 exact
// @ 0x101c0b20 exact
template class std::basic_stringstream<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> >;
