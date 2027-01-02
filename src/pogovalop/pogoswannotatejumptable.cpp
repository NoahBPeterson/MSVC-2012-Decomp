// Keeps the profiled values of a switch that are in the range of its jump table.
#include "probeinfo.h"
#include "tuple.h"
struct tagPROBEINFO;

char *getmem(unsigned, unsigned);
// @ 0x1021c090 forced shrinkwrap off
void PogoSwAnnotateJumpTable(Tuple *t, tagPROBEINFO *result, tagPROBEINFO *profile, long low, long high)
{
    int isSigned = (t->type.bits & 0x1f000) == 0x1000;
    unsigned count = *profile->value.count;
    if (!count)
        return;
    *result->value.values = (__int64 *)getmem(0, count * sizeof(__int64));
    *result->value.counts = (__int64 *)getmem(0, count * sizeof(__int64));
    unsigned kept = 0;
    for (unsigned i = 0; i < count; i++) {
        long value = (long)(*profile->value.values)[i];
        if (isSigned) {
            if (value < low)
                continue;
            if (value > high)
                break;
        } else {
            if ((unsigned long)value < (unsigned long)low)
                continue;
            if ((unsigned long)value > (unsigned long)high)
                break;
        }
        if ((*profile->value.counts)[i]) {
            (*result->value.values)[kept] = value - low;
            (*result->value.counts)[kept] = (*profile->value.counts)[i];
            kept++;
        }
    }
    *result->value.count = kept;
}
