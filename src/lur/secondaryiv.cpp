// Determines dominance and post-dominance for each secondary induction variable in a loop.
// Both callees are named with class Tuple (PAVTuple in the public names), so it is a class here.
#include "loop.h"
class Tuple;



int __fastcall LurStridePostDominatesFullAnalysis(tagLOOP *loop, Tuple *stride, Tuple *iv);
int __fastcall LurStrideDominates(tagLOOP *loop, Tuple *stride, Tuple *iv);

// @ 0x10088800 forced 0,1,2,4,5,6,3
void __fastcall LurSecondaryIvPositions(tagLOOP *loop)
{
    for (tagSEC *cur = loop->secondaryIvs; cur; cur = cur->next) {
        int dom = 0;
        int postDom = LurStridePostDominatesFullAnalysis(loop, cur->stride_8, cur->iv);
        if (!postDom)
            dom = LurStrideDominates(loop, cur->stride_8, cur->iv);
        cur->dominates = dom;
        cur->postDominates = postDom;
    }
}
