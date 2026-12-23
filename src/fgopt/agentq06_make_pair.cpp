// @ 0x10166d60 open 60%
// A library make_pair from fgopt.obj, instantiated from the compiler's own headers.
#include "pool.h"
#include <utility>
#include <vector>

class Tuple;

template std::pair<Tuple *, std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > >
std::make_pair<Tuple *&, std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > >(
    Tuple *&, std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > &&);
