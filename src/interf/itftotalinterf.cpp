// Whether two tuples interfere over their whole range.
#include "internal.h"
#include "accessors.h"
#include "context.h"

CHECKED_READ(field_24)

struct IndirInfo {
    char pad_0[8];
    unsigned char kind_8;
    char pad_9[3];
    int field_c;
    char pad_10[0x14];
    int field_24;
    int field_28;
};

int __fastcall ItfSymsTotalInterf(tagSYM *, tagSYM *);
int __fastcall IndirCompleteOverlap(Tuple *, Tuple *);

// @ 0x100e49e0 forced 0,2,3,16,21,4,5,20,22,23,9,10,11,12,13,14,15,1,17,18,19~/6,7,8
int __fastcall ItfTotalInterf(Tuple *a, Tuple *b)
{
    if (a == b)
        return 1;
    switch (a->kind) {
    case 1: {
        IndirInfo *pa = (IndirInfo *)a->field_28;
        if (pa->kind_8 != 2) {
            if (b->kind != 1)
                return 0;
            IndirInfo *pb = (IndirInfo *)b->field_28;
            if (!pb)
                return 0;
            if (pa->field_c != pb->field_c)
                return 0;
            return pa->field_28 <= pb->field_28 && pa->field_24 + pa->field_28 >= pb->field_24 + pb->field_28;
        }
        break;
    }
    case 2:
        break;
    case 6: {
        if (b->kind != 6) return 0;
        IndirInfo *pa = (IndirInfo *)a->field_28;
        if ((unsigned)pa != (unsigned)b->field_28)
            return 0;
        if ((unsigned)pa < (unsigned)((void *&)tlsContext.firstIndirect))
            return 0;
        return IndirCompleteOverlap(a, b);
    }
    default:
        return 0;
    }
    if (b->kind != 2) {
        if (b->kind != 1)
            return 0;
        IndirInfo *pb = (IndirInfo *)b->field_28;
        if (pb && pb->kind_8 != 2)
            return 0;
    }
    return ItfSymsTotalInterf(a->sym, b->sym);
}
