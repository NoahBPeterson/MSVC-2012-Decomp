#include "tuple.h"
struct tagSYM;
struct tagSYM {
    char field_0[0x18];
    Tuple *def;
};
int MdmHoistIntrinsicCalls(unsigned short intrinsic);

// Whether an intrinsic can move out of a loop.
// @ 0x1018f3c0 forced 0,1,2,5,6,7,3,4
int MscHoistIntrinTuple(Tuple *t)
{
    switch (t->intrinNum) {
    case 0x737:
    case 0x738:
        return t->src->next->sym->def->src->reg != 0;
    case 0x739:
    case 0x73a:
    case 0x73b:
        return MdmHoistIntrinsicCalls(t->intrinNum);
    case 0x73c:
    case 0x73d:
    case 0x73e:
    case 0x73f:
    case 0x740:
    case 0x741:
        return 0;
    default:
        return MdmHoistIntrinsicCalls(t->intrinNum);
    }
}
