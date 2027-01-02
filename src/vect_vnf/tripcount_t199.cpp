// Building a vectoriser trip count from a loop's bounds.
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };
#include "tuple.h"

struct TripInfo {
    Tuple *field_0;
    Tuple *field_4;
    char pad[0x14];
    Tuple *field_1c;
    char pad2[0x19];
    unsigned char kind;                    // +0x39
};

Tuple *__fastcall VNF_GenerateTripCount(Tuple *, Tuple *, Tuple *, __int64, TupleType, bool, bool, Tuple *);

// @ 0x101a6e90 forced 0,1,2,4,3; frame align on
Tuple *__fastcall VNF_GenerateTripCount(Tuple *t, TupleType type, bool a, Tuple *b)
{
    Tuple *x = Tuple::Copy(((TripInfo *)t->field_3c)->field_4, MEMPOOL_DEFAULT);
    Tuple *y = Tuple::Copy(((TripInfo *)t->field_3c)->field_0, MEMPOOL_DEFAULT);
    TripInfo *info = (TripInfo *)t->field_3c;
    Tuple *z = info->field_1c;
    __int64 count = z->value;
    // The two kind tests each read the byte from memory.
    return VNF_GenerateTripCount(t, y, x, count, type,
                                 ((volatile TripInfo *)info)->kind == 5 || info->kind == 6, a, b);
}
