// build: ltcg
// Building new lifetime ranges from an availability window.
#include "fleet/ncolor_internal_s003.h"
#include "fleet/ncolor_s003.h"

struct RgnLink {
    RgnLink *next;                                  // 0x0
    int field_4;
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};

struct tagNCOLTUPNUMLIST;
struct tagNCOLLIFETIME {
    char pad[0x1c];
    tagNCOLTUPNUMLIST *appears;                     // 0x1c: the positions at which the value appears
};

struct tagNCOLRANGE {
    unsigned start;                                 // 0x0
    unsigned end;                                   // 0x4
    char pad[0xc];
    int field_14;                                   // 0x14
};

struct AllocatorState {
    char pad_0[0xf668];
    tagNCOLRANGE *ranges;                           // 0xf668
};
__declspec(thread) AllocatorState tls_0;

// The allocator's state, read through a pointer: its address is worked out once, and a store through another pointer
// makes the fields be read again.
static __forceinline AllocatorState *State()
{
    AllocatorState *state = &tls_0;
    __assume(state != 0);
    return state;
}

unsigned NColFillInRangesAppears(tagNCOLTUPNUMLIST *, tagNCOLRANGE *, int);

// @ 0x100c7120 forced 0,2,3,4,9,10,1,5,6,11,12,7,8,14,13; speed off; counts entry=1000 fill; reg out$1 edx; reg n$1 edi; reg t224 ecx; order 3 5 < 1
void NColNewTupleRangesFromWindow(unsigned first, unsigned last,
        tagNCOLLIFETIME *life, tagNCOLREGION *rgn, int *count)
{
    tagNCOLRANGE *out = State()->ranges;
    int n = 0;
    for (RgnLink *r = (RgnLink *)rgn->field_10; r; r = r->next) {
        if (r->start > last)
            break;
        if (r->end < first)
            continue;
        if (r->start > first)
            out->start = r->start;
        else
            out->start = first;
        if (r->end < last)
            out->end = r->end;
        else
            out->end = last;
        out->field_14 = 0;
        out++;
        n++;
    }
    tagNCOLRANGE *ranges = State()->ranges;
    tagNCOLTUPNUMLIST *appears = life->appears;
    *count = n;
    NColFillInRangesAppears(appears, ranges, n);
}
