#include "fleet/tuple_s016.h"
#include <map>
#include "pool.h"

typedef std::map<unsigned, unsigned, std::less<unsigned>, UTCPoolAllocator<0, std::pair<unsigned, unsigned> > > NumberMap;
template<int Pool, class T> T *Allocate();             // subq_10226870.cpp has this one

class TupleToHLSLCodeSegLocMap {
public:
    TupleToHLSLCodeSegLocMap(Tuple *t);
    void *field_0;
    Tuple *tuple;
    int field_8;
    short field_c;
    short field_e;
    NumberMap *field_10;
};

// @ 0x1022a0f0 exact
TupleToHLSLCodeSegLocMap::TupleToHLSLCodeSegLocMap(Tuple *t)
{
    field_0 = 0;
    field_10 = 0;
    tuple = t;
    field_8 = 1;
    field_c = 1;
    field_10 = Allocate<0, NumberMap>();
}
