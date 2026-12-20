// build: ltcg
// Whether the lifetime ranges from the one holding `first` up to the one holding `last` run without a gap, where each
// range that ends inside a block is also an end of one of the region's own ranges.
#include "fleet/tuple_s003.h"

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    tagNCOLTUPRGN *prev;
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};

struct tagNCOLREGION {
    char pad_0[0x10];
    tagNCOLTUPRGN *ranges;                          // 0x10
};

// One piece of a lifetime (0x18 bytes).
struct tagNCOLRANGE {
    unsigned begin;                                 // 0x0
    unsigned end;                                   // 0x4
    char pad_8[0xc];
    int field_14;                                   // 0x14
};

// The allocator's part of the thread's block (offsets within it).
struct AllocatorState {
    char pad_0[0xf648];
    char *blockData;                                // 0xf648, 0x34 bytes per block
    char pad_f64c[4];
    unsigned *blockOf;                              // 0xf650, the block a tuple is in
    char pad_f654[0x14];
    tagNCOLRANGE *ranges;                           // 0xf668
};
extern __declspec(thread) AllocatorState tls_0;

// @ 0x10190d90 open 86% regalloc: logic is right; the original copies `last` into edi at entry and keeps the loop counter in edx (last spilled to a stack slot), this build keeps the counter in edi and e in edx; the original also has a second copy of the return-0 epilogue
int __fastcall NColRangesCover(unsigned first, unsigned last, int n, tagNCOLREGION *region)
{
    int j = 0;
    tagNCOLRANGE *cur = tls_0.ranges;
    for (; j < n; j++, cur++) {
        if (cur->end >= first)
            break;
    }
    if (cur->begin > first)
        return 0;
    while (j < n) {
        unsigned e = cur->end;
        if (e >= last)
            break;
        if (*(unsigned *)(tls_0.blockData + tls_0.blockOf[e] * 0x34 + 0x58) - 1 > e) {
            tagNCOLTUPRGN *r = region->ranges;
            for (;; r = r->next) {
                if (!r || r->start > e)
                    return 0;
                if (r->end == e)
                    break;
            }
        } else if (cur->field_14 != 0)
            return 0;
        j++;
        cur++;
    }
    if (j == n)
        return 0;
    if (cur->begin > last)
        return 0;
    return 1;
}
