// build: ltcg /Ob0
// Library stream template members from p2dpc.obj.
#include <sstream>
#include "pool.h"

// @ 0x1023a9d0 exact
template class std::basic_stringstream<char, std::char_traits<char>, UTCPoolAllocator<8, char> >;
template class std::basic_stringstream<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<8, unsigned short> >;
