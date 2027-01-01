// SSR-to-be-allocated helpers in misc.obj.
#include "fleet/tuple_s057.h"
#include "fesymbol.h"

extern void __fastcall MscRemoveSsrFromToBeAllocated(tagSYMBOL *sym);

struct SsrItem {
    SsrItem *next;                                    // 0x0
    tagSYMBOL *owner;                                 // 0x4
};

#pragma pack(push, 1)
struct SsrSegs {
    char pad[0x47];
    SsrItem *head;                                    // 0x47, unaligned
};

#pragma pack(pop)

// @ 0x101d6c70 exact
void __fastcall MscSwapSsrToBeAllocatedSegs(tagSYMBOL *a, tagSYMBOL *b)
{
    if (a->section_c == b->section_c)
        return;
    if (a->section_c) {
        for (SsrItem *p = ((SsrSegs *)a->section_c)->head; p; p = p->next) {
            if (p->owner == a) {
                p->owner = b;
                break;
            }
        }
    }
    MscRemoveSsrFromToBeAllocated(b);
}
