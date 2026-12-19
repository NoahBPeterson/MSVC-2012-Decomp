// The loop-exit frequency heuristic of the pogo pass.
// build: ltcg /Oy

struct tagLOOP;
struct tagBLOCK {
    tagBLOCK *next;        // 0x00
    char field_4[0xa8];
    tagLOOP *field_ac;     // 0xac: the loop the block belongs to
};

// Stand-in for the not yet matched BpIsExitBlock (0x101a12c0, which reads [ecx+0x24]
// and walks a list without touching ecx or edx). The whole-program link needs to see
// that it keeps ecx: the caller compares loop pointers held in ecx across the call.
__declspec(noinline) int __fastcall BpIsExitBlock(tagLOOP *loop, tagBLOCK *block)
{
    return loop != (tagLOOP *)block;
}

// Heuristic for how a loop exit splits the frequency: -1 when unknown.
// @ 0x10083070 forced 0,3,4,1,2
int __fastcall BpLoopExitHeuristic(tagBLOCK *block, tagBLOCK *block2, tagBLOCK *unused)
{
    if (block->field_ac) {
        if (BpIsExitBlock(block->field_ac, block))
            return block2->field_ac == block->field_ac;
    }
    return -1;
}
