// build: ltcg /Zc:wchar_t-
// Library stream template members from context.obj.
#include <sstream>
#include "pool.h"

// @ 0x101bd204 exact
// @ 0x101bd300 exact
template class std::basic_stringstream<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> >;
