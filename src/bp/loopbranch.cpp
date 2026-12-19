// Returns the loop branch prediction direction (0 = first target, 1 = second, -1 = none).
struct tagBLOCK;

struct tagLOOP {
    char pad_00[0x14];
    tagBLOCK *header; // 0x14
};

struct tagBLOCK {
    char pad_00[0xac];
    tagLOOP *loop;    // 0xac
};

int __fastcall BpIsExitBlock(tagLOOP *loop, tagBLOCK *blk);

// @ 0x100830a0 open 100% other: whole body; original relies on LTCG keeping ecx intact across BpIsExitBlock and places the taken check after fall
int __fastcall BpLoopBranchHeuristic(tagBLOCK *cur, tagBLOCK *taken, tagBLOCK *fall)
{
    tagLOOP *loop = cur->loop;
    if (!loop)
        return -1;
    if (taken == loop->header || taken->loop != loop) {
        if (BpIsExitBlock(loop, taken))
            return 0;
    }
    if (fall->loop != loop && BpIsExitBlock(loop, fall))
        return 1;
    return -1;
}
