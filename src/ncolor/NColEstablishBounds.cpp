// build: ltcg
// The lowest and highest position, within one loop's blocks, at which the region is used or defined where one of its ranges is live.
#include "fleet/tuple_s003.h"

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;                              // 0x4
};

struct tagNCOLREGION {
    char pad_0[0x14];
    tagNCOLTUPNUMLIST *defs;                        // 0x14
    tagNCOLTUPNUMLIST *uses;                        // 0x18
};

// One piece of a lifetime (0x18 bytes, NColBestCoverage's f668 entries).
struct tagNCOLRANGE {
    unsigned begin;                                 // 0x0
    unsigned end;                                   // 0x4
    char pad_8[0x10];
};

struct BlockData {
    char pad_0[0x24];
    unsigned start;                                 // 0x24, the block's first tuple
    char pad_28[0xc];
};

// The allocator's part of the thread's block (offsets within it).
struct AllocatorState {
    char pad_0[0xf648];
    BlockData *blockData;                           // 0xf648
    char pad_f64c[4];
    unsigned *blockOf;                              // 0xf650, the block a tuple is in
    char pad_f654[0x14];
    tagNCOLRANGE *ranges;                           // 0xf668
};
extern __declspec(thread) AllocatorState tls_0;

// @ 0x10190e50 open 76% regalloc: logic is right (returns 1 with the first block whose appearances leave the range, else 0); the original reloads the block table and the tuple-to-block table everywhere and keeps no copy, this build keeps one in a stack slot and tests with one cmp and jb/ja
int __fastcall NColEstablishBounds(tagNCOLREGION *region, int n, unsigned first, unsigned last,
                                   unsigned *outLow, unsigned *outHigh)
{
    AllocatorState *state = &tls_0;
    __assume(state != 0);
    tagNCOLRANGE *cur = state->ranges;
    unsigned b = state->blockOf[first];
    unsigned lastBlock = state->blockOf[last];
    int j = 0;
    unsigned okLow = 0, okHigh = 0;
    for (; b <= lastBlock; b++) {
        unsigned start = *(unsigned *)((char *)state->blockData + b * 0x34 + 0x24);
        unsigned end = *(unsigned *)((char *)state->blockData + b * 0x34 + 0x58) - 1;
        while (j < n && cur->end < start) {
            j++;
            cur++;
        }
        if (j == n)
            break;
        unsigned begin = cur->begin;
        if (begin > end)
            continue;
        unsigned lo = (unsigned)-1, hi = 0;
        for (tagNCOLTUPNUMLIST *u = region->uses; u; u = u->next) {
            if (state->blockOf[u->position] < b)
                continue;
            if (state->blockOf[u->position] > b)
                break;
            if (u->position < lo)
                lo = u->position;
            hi = u->position;
        }
        for (tagNCOLTUPNUMLIST *d = region->defs; d; d = d->next) {
            if (state->blockOf[d->position] < b)
                continue;
            if (state->blockOf[d->position] > b)
                break;
            if (d->position < lo)
                lo = d->position;
            if (d->position > hi)
                hi = d->position;
        }
        if (!hi)
            continue;
        if (begin > lo || cur->end < hi) {
            *outLow = lo;
            *outHigh = hi;
            return 1;
        }
        okLow = lo;
        okHigh = hi;
    }
    *outLow = okLow;
    *outHigh = okHigh;
    return 0;
}
