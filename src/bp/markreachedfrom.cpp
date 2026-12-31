// Marks every block reachable from the given block using its bitvector.
#include "block.h"
#include "bitvector.h"


struct tagBLOCKLIST {
    tagBLOCK *head;          // 0x00
};

struct tagFUNC {
    char pad_00[0x08];
    tagBLOCKLIST *blocks;    // 0x08
};

extern const unsigned __int64 BIT_masks[];

// @ 0x10083260 forced 0,1,2,3,5,6,7,4
void __fastcall BpMarkReachedFrom(tagFUNC *func, tagBLOCK *from)
{
    for (tagBLOCK *b = func->blocks->head; b; b = b->next) {
        unsigned int id = from->id_u;
        if (b->doms_a8->words[id >> 6] & BIT_masks[id & 0x3f])
            b->flags_24_u &= ~1u;
        else
            b->flags_24_u |= 1u;
    }
}
