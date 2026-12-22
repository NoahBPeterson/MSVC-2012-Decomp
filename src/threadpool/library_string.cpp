// build: ltcg
// Library allocator member from threadpool.obj.
#include <string>
#include <vector>
#include "pool.h"

// @ 0x100f2610 exact
template class std::basic_string<char, std::char_traits<char>, std::allocator<char> >;
template class std::vector<char, std::allocator<char> >;
