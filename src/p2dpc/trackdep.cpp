// build: ltcg
struct tagSYM;
struct tagBV;
#include "symbol.h"
unsigned char __fastcall SbvTestBit(tagBV *, unsigned long);
void __fastcall SbvSetBit(tagBV *, unsigned long);

struct PointsToAnalysis {
private:
    int __thiscall TrackMultiDep(tagSYM *, tagSYM *);
    int __thiscall TrackDep(tagSYM *, tagSYM *);
};

// TrackMultiDep (0x10237230, p2dpc/multidep.cpp) never reads `this`: with its body here the link does not load ecx
// for the call.
__declspec(noinline) int __thiscall PointsToAnalysis::TrackMultiDep(tagSYM *a, tagSYM *b)
{
    int changed = 0;
    if (!SbvTestBit((tagBV *)a->field_40, b->index_int)) {
        SbvSetBit((tagBV *)a->field_40, b->index_int);
        changed = 1;
    }
    if (!b->base->read) {
        b->base->read = 1;
        changed = 1;
    }
    if (!a->base->written) {
        a->base->written = 1;
        changed = 1;
    }
    return changed;
}

// Marks b in a's set; true when it was not there yet.
static __forceinline int TrackSingleDep(tagSYM *a, tagSYM *b)
{
    unsigned long bit = b->index_int;
    if (SbvTestBit((tagBV *)a->field_40, bit))
        return 0;
    SbvSetBit((tagBV *)a->field_40, bit);
    return 1;
}

// The two outer arms do the same when b is no aggregate; the compiler merges them and leaves the `test edx, edx`
// of the inner condition behind, as the original has it.
// @ 0x102371c0 exact
int __thiscall PointsToAnalysis::TrackDep(tagSYM *a, tagSYM *b)
{
    int result = 0;
    int flag = 0;
    unsigned base = (a->type.bits >> 12) & 0x1f;
    if (base == 6 || base == 7)
        flag = 1;
    base = (b->type.bits >> 12) & 0x1f;
    if (base == 6 || base == 7) {
        if (flag)
            result = TrackMultiDep(a, b);
        else
            result = TrackSingleDep(a, b);
    } else if (flag) {
        result = TrackSingleDep(a, b);
    } else {
        result = TrackSingleDep(a, b);
    }
    return result;
}
