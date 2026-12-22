// Library template members from p2dpc.obj.
#include "pool.h"
#include <algorithm>
#include <regex>
#include <vector>
#include <xutility>

// @ 0x102286b0 exact
template const char *std::_Find<const char *, char>(const char *, const char *, const char &);

// @ 0x10229190 exact
template class std::vector<std::sub_match<const char *>,
                           UTCPoolAllocator<8, std::sub_match<const char *> > >;
