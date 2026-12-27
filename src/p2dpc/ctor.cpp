#include "fleet/tuple_s016.h"

// Allocate<8, std::map<unsigned, unsigned> > (p2dpc.obj, 0x10226870)
void *sub_10226870();

class TupleToHLSLCodeSegLocMap {
public:
    TupleToHLSLCodeSegLocMap(Tuple *t);
    void *field_0;
    Tuple *tuple;
    int field_8;
    short field_c;
    short field_e;
    void *field_10;
};

// @ 0x1022a0f0 exact
TupleToHLSLCodeSegLocMap::TupleToHLSLCodeSegLocMap(Tuple *t)
{
    field_0 = 0;
    field_10 = 0;
    tuple = t;
    field_8 = 1;
    field_c = 1;
    field_10 = sub_10226870();
}
