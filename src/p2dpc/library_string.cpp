// build: ltcg
// Library string and buffer members from p2dpc.obj.
// @ 0x10229440 exact
#include <string>
#include <sstream>
#include <vector>
#include "pool.h"

template class std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<7, char> >;
template class std::basic_string<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<7, unsigned short> >;
template class std::basic_stringbuf<char, std::char_traits<char>, UTCPoolAllocator<7, char> >;
template class std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<7, unsigned short> >;
template class std::basic_string<char, std::char_traits<char>, std::allocator<char> >;
template class std::vector<char, std::allocator<char> >;
