// Determines dominance and post-dominance for each secondary induction variable in a loop.
struct Tuple;

struct SecondaryIv {
    Tuple *iv;          // 0x00
    int pad_04;         // 0x04
    Tuple *stride;      // 0x08
    int dominates;      // 0x0c
    int postDominates;  // 0x10
    SecondaryIv *next;  // 0x14
};

struct tagLOOP {
    char pad_00[0x44];
    SecondaryIv *secondaryIvs;
};

int __fastcall LurStridePostDominatesFullAnalysis(tagLOOP *loop, Tuple *stride, Tuple *iv);
int __fastcall LurStrideDominates(tagLOOP *loop, Tuple *stride, Tuple *iv);

// @ 0x10088800 open 80% frame: whole body; original saves postDom in [ebp-4] and zeroes ebx before the first call, moving LurStrideDominates to the end; forcing spill:_postDom$1 also spills loop into [ebp-4]
void __fastcall LurSecondaryIvPositions(tagLOOP *loop)
{
    for (SecondaryIv *cur = loop->secondaryIvs; cur; cur = cur->next) {
        int postDom = LurStridePostDominatesFullAnalysis(loop, cur->stride, cur->iv);
        int dom = 0;
        if (!postDom)
            dom = LurStrideDominates(loop, cur->stride, cur->iv);
        cur->dominates = dom;
        cur->postDominates = postDom;
    }
}
