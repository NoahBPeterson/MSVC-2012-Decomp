// Keeps the profiled values of a switch that are in the range of its jump table.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagPROBEINFO { char field_0[0x10]; unsigned *count; __int64 **values; __int64 **counts; };

char *getmem(unsigned, unsigned);
// @ 0x1021c090 forced shrinkwrap off
void PogoSwAnnotateJumpTable(Tuple *t, tagPROBEINFO *result, tagPROBEINFO *profile, long low, long high)
{
    int isSigned = (t->type.bits & 0x1f000) == 0x1000;
    unsigned count = *profile->count;
    if (!count)
        return;
    *result->values = (__int64 *)getmem(0, count * sizeof(__int64));
    *result->counts = (__int64 *)getmem(0, count * sizeof(__int64));
    unsigned kept = 0;
    for (unsigned i = 0; i < count; i++) {
        long value = (long)(*profile->values)[i];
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
        if ((*profile->counts)[i]) {
            (*result->values)[kept] = value - low;
            (*result->counts)[kept] = (*profile->counts)[i];
            kept++;
        }
    }
    *result->count = kept;
}
