// build: ltcg
// Returns the loop branch prediction direction (0 = first target, 1 = second, -1 = none).
// The whole-program link knows that BpIsExitBlock leaves ecx (the loop) alone, so the second call needs no reload;
// the body below stands in for it and does the same.
#include "block.h"

struct tagLOOP {
    char pad_00[0x14];
    tagBLOCK *header; // 0x14
};


__declspec(noinline) int __fastcall BpIsExitBlock(tagLOOP *loop, tagBLOCK *blk)
{
    // The real one walks the loop's exits; it only reads its two arguments.
    return blk->loop == loop;
}

// @ 0x100830a0 forced 0,8,9,1,3,6,7,2,4,5
int __fastcall BpLoopBranchHeuristic(tagBLOCK *cur, tagBLOCK *taken, tagBLOCK *fall)
{
    tagLOOP *loop = cur->loop;
    if (!loop)
        return -1;
    if (taken == loop->header)
        return 1;
    if (taken->loop != loop && BpIsExitBlock(loop, taken))
        return 0;
    if (fall->loop != loop && BpIsExitBlock(loop, fall))
        return 1;
    return -1;
}
