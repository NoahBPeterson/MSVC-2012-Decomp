// Breaking SDSU chains and computing local-symbol addresses.
#include "fleet/bgi_s029.h"

extern Tuple *__fastcall BreakIntrinsicSDSU(Tuple *t);
extern Tuple *__fastcall BreakCallSDSU(Tuple *t);

// @ 0x101c56b0 forced frame align pad
void __fastcall BreakSDSUList(Tuple *t)
{
    Tuple *cur = t->next;
    while (cur) {
        if ((*(unsigned char *)((char *)cur + 0xd) & 1) && HasBrokenSDSUSrc(cur, t)) {
            if (cur->kind == 0x11 && *(unsigned *)((char *)cur + 8) == 0x546)
                BreakBranchSDSU(cur);
            else if (cur->kind == 0x12)
                BreakIntrinsicSDSU(cur);
            else if (cur->kind == 0xe)
                BreakCallSDSU(cur);
            else
                BreakSrcSDSU(cur);
        }
        if (IsBlockBoundary(cur))
            break;
        cur = cur->next;
    }
}
