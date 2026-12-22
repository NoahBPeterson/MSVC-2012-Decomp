// build: ltcg
// Library containers the compiler uses, instantiated from the compiler's own headers. About 1,270 functions of c2.dll
// are like these: the source is known, only the element type, the allocator and the options have to be right.
#include <list>
#include <string>
#include <vector>
#include "pool.h"

class Tuple;

template class std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> >;
template class std::list<Tuple *, UTCPoolAllocator<33, Tuple *> >;
template class std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<8, char> >;
template class std::basic_string<char, std::char_traits<char>, std::allocator<char> >;

// @ 0x1004ebb0 exact
// @ 0x100f2740 forced 0,2,3,4,5,1
// @ 0x100f30a0 exact
// @ 0x100fab80 exact
// @ 0x101018a0 exact
// @ 0x101018d0 forced 0,1,4,2/3
// @ 0x10101a60 exact
// @ 0x10101a80 forced 0,1,3,4,5,7,8,10,11,2,6,9
// @ 0x101665e0 forced 0,3,4,1,2
// @ 0x101a94a0 exact
// @ 0x101a94f0 exact
// @ 0x101a9510 forced 0,2,3,4,5,6,7,1
// @ 0x101b1dc0 exact
// @ 0x101b4010 exact
// @ 0x101c01b0 exact
// @ 0x101c01c0 exact
// @ 0x101c0980 exact
// @ 0x101d0de0 exact
// @ 0x101d43c0 exact
// @ 0x101e70e0 exact
// @ 0x10223360 exact
// @ 0x102233c0 exact
// @ 0x1022a610 exact
// @ 0x10238b30 exact
// @ 0x1023af30 exact
// @ 0x1023b100 exact
// @ 0x1023b150 exact
