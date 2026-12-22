// build: ltcg /Ob0
// Library containers the compiler uses, instantiated from the compiler's own headers.
#include <list>
#include <string>
#include <vector>
#include "pool.h"

class Tuple;

// @ 0x100f2350 exact
// @ 0x10101910 exact
// @ 0x10101990 exact
// @ 0x10166f20 exact
template class std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> >;
template class std::list<Tuple *, UTCPoolAllocator<33, Tuple *> >;
template class std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<8, char> >;
template class std::basic_string<char, std::char_traits<char>, std::allocator<char> >;
template class std::vector<unsigned long, std::allocator<unsigned long> >;
