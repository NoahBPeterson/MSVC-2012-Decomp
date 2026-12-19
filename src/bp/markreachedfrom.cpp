// Marks every block reachable from the given block using its bitvector.
struct tagBV {
    unsigned __int64 *words; // 0x00
};

struct tagBLOCK {
    tagBLOCK *next;          // 0x00
    char pad_04[0x20];
    unsigned int flags;      // 0x24
    char pad_28[0x80];
    tagBV *doms;             // 0xa8
    char pad_ac[0x0c];
    unsigned int id;         // 0xb8
};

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
        unsigned int id = from->id;
        if (b->doms->words[id >> 6] & BIT_masks[id & 0x3f])
            b->flags &= ~1u;
        else
            b->flags |= 1u;
    }
}
