// Making a physical register available.
#include "fleet/ncolor_internal_s003.h"
#include "context.h"

struct tagSYM;
struct tagNCOLREGION;

struct RegBV {
    char pad[0xc];
    unsigned count;                                 // 0xc
};

struct RegRegion {
    char pad[0x10];
    RegBV *field_10;                                // 0x10
    char pad2[0x10];
    unsigned field_24;                              // 0x24: first position
    unsigned field_28;                              // 0x28: last position
};

// The window just made available: two copies of [start, point] and a valid flag.
struct tagNCOLRANGE {
    unsigned field_0;
    unsigned field_4;
    unsigned field_8;
    unsigned field_c;
    unsigned field_10;
};

tagSYM *NColSelectPhysregToMakeAvail(tagSYM *, unsigned, unsigned, tagBV *, unsigned int *);
void NColAddToPhysregSpillList(tagSYM *, unsigned, unsigned);

// @ 0x10222350 forced reg t240 ecx
tagSYM *NColMakePhysregAvail(tagSYM *sym, tagNCOLREGION *region, tagBV *bv)
{
    unsigned slots[2];                               // two push ecx: the out value is the second slot
    unsigned &out = slots[1];
    RegRegion *r = (RegRegion *)region;
    unsigned end = r->field_28;                      // end before start: keeps end in edi like the original
    unsigned start = r->field_24;
    if (r->field_10->count < end)
        end = r->field_10->count;
    tagSYM *result = NColSelectPhysregToMakeAvail(sym, start, end, bv, &out);
    unsigned point = out;
    NColAddToPhysregSpillList(result, start, point);
    if ((1 << tlsContext.tuples[point]->kind) & 0xa0000)      // a branch or switch ends the window
        tlsContext.tls_f694 = 1;
    tagNCOLRANGE *st = tlsContext.tls_f668;
    st->field_4 = point;
    st->field_c = point;
    st->field_0 = start;
    st->field_8 = start;
    st->field_10 = 1;
    return result;
}
