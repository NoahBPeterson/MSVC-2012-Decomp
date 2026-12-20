// For every block of a hot zone: each block it nests into that lies outside one of the block's own zones makes the
// block an exit (entry) of that zone; a block with a weight (field_c0) marks all its zones.
#include "ncolor.h"

struct tagBV;
unsigned char FbvTestBit(tagBV *bv, unsigned long bit);
char *getmem(unsigned pool, unsigned size);

struct tagHOTZONE;

struct NCOLZONEENTRY {
    struct tagBLOCK *block;                         // 0x0
    NCOLZONEENTRY *next;                            // 0x4
};

struct tagHOTZONE {
    tagHOTZONE *parent;                             // 0x0
    char pad_4[8];
    struct tagBLOCK *entry;                         // 0xc
    struct tagBLOCK *last;                          // 0x10
    NCOLZONEENTRY *entries;                         // 0x14
    char pad_18[8];
    int field_20;                                   // 0x20
};

struct ZoneBlockNest {
    ZoneBlockNest *next;                            // 0x0
    char pad_4[8];
    struct tagBLOCK *nested;                        // 0xc
};

struct tagBLOCK {
    tagBLOCK *next;                                 // 0x0
    char pad_4[8];
    ZoneBlockNest *nests;                           // 0xc
    char pad_10[0x8c];
    tagBV *field_9c;                                // 0x9c
    char pad_a0[0x14];
    tagHOTZONE *zone;                               // 0xb4
    unsigned cluster;                               // 0xb8
    char pad_bc[4];
    short field_c0;                                 // 0xc0
};

int NColHotZoneIsParent(tagHOTZONE *photz, tagHOTZONE *photzWalk);

// @ 0x10082180 open 86% regalloc: original keeps nested in edi and spills the nest cursor, shows no shrink-wrap and enters the block loop at its test
void NColFindHotZoneEntryExits(tagHOTZONE *zone)
{
    tagBLOCK *blk;
    tagBLOCK *nested;
    ZoneBlockNest *nest;
    tagHOTZONE *z;
    if (!zone)
        return;
    blk = zone->entry;
    while (blk) {
        nest = blk->nests;
        while (nest) {
            z = blk->zone;
            nested = nest->nested;
            while (z) {
                if (NColHotZoneIsParent(z, nested->zone))
                    break;
                NCOLZONEENTRY *e = z->entries;
                while (e && e->block != blk)
                    e = e->next;
                if (!e) {
                    NCOLZONEENTRY *n = (NCOLZONEENTRY *)getmem(8, 12);
                    n->block = blk;
                    n->next = z->entries;
                    z->entries = n;
                    if (!z->entry || !FbvTestBit(blk->field_9c, z->entry->cluster))
                        z->field_20 = 1;
                }
                z = z->parent;
            }
            nest = nest->next;
        }
        if (blk->field_c0) {
            for (z = blk->zone; z; z = z->parent)
                z->field_20 = 1;
        }
        if (blk == zone->last)
            break;
        blk = blk->next;
    }
}
