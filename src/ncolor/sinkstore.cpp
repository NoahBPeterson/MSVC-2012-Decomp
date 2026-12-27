// build: ltcg
// Attempting to sink a store out of a hot zone to after the zone's exit block.
#include "context.h"

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

struct tagSYM {
    char pad_0[0xa];
    unsigned char flags2;                           // 0x0a
    char pad_b[0x1];
    tagSYM *home;                                   // 0x0c
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    char pad_d[0xb];
    Tuple *prev;                                    // 0x18
    char pad_1c[0x8];
    tagSYM *sym;                                    // 0x24
    char pad_28[0x8];
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
};

struct tagBLOCK;
struct tagHOTZONE;

struct BlockArc {
    char pad_0[0xc];
    tagBLOCK *target;                               // 0x0c
};

struct tagBLOCK {
    tagBLOCK *prev;                                 // 0x00
    char pad_4[0x8];
    BlockArc *succs;                                // 0x0c
    char pad_10[0xc];
    Tuple *firstTup;                                // 0x1c
    char pad_20[0x94];
    tagHOTZONE *zone;                               // 0xb4
    int number;                                     // 0xb8
};

struct ZoneExit {
    tagBLOCK *block;                                // 0x00
    ZoneExit *next;                                 // 0x04
};

struct tagHOTZONE {
    tagHOTZONE *parent;                             // 0x00
    char pad_4[0x8];
    tagBLOCK *firstBlock;                           // 0x0c
    tagBLOCK *lastBlock;                            // 0x10
    ZoneExit *exits;                                // 0x14
    char pad_18[0x8];
    int field_20;                                   // 0x20
};

struct RegionLoad {
    RegionLoad *next;                               // 0x00
    char pad_4[0x10];
    unsigned pos;                                   // 0x14
    char pad_18[0x4];
    unsigned char flags;                            // 0x1c
};

struct tagNCOLREGION {
    tagNCOLREGION *next;                            // 0x00
    char pad_4[0x1c];
    RegionLoad *loads;                              // 0x20
};

struct tagNCOLLIFETIME {
    char pad_0[0x8];
    tagNCOLREGION *regions;                         // 0x08
};

struct tagNCOLTUPRGN;

struct BlockData {
    char pad_0[0x24];
    unsigned firstTup;                              // 0x24
    char pad_28[0xc];
};

struct TupleRefs {
    TupleRefs *next;                                 // 0x00
    Tuple *store;                                   // 0x04
    Tuple *where;                                   // 0x08
    Tuple *first;                                   // 0x0c
    Tuple *end;                                     // 0x10
};

// Kept out of line so whole-program optimization sees that it leaves ecx (zone) intact.
__declspec(noinline) int __fastcall NColHotZoneIsParent(tagHOTZONE *photz, tagHOTZONE *photzWalk)
{
    for (; photzWalk; photzWalk = photzWalk->parent)
        if (photz == photzWalk)
            return 1;
    return 0;
}

__declspec(noinline) int __fastcall NColZoneIsProblematic(tagHOTZONE *zone)
{
    if (zone->field_20)
        return 1;
    ZoneExit *entry = zone->exits;
    if (!entry)
        return 1;
    tagBLOCK *target = zone->lastBlock->prev;
    while (entry) {
        tagHOTZONE *z = (tagHOTZONE *)entry->block->succs;
        while (z) {
            tagBLOCK *other = z->firstBlock;
            if (other != target) {
                if (!NColHotZoneIsParent(zone, other->zone))
                    return 1;
            }
            z = z->parent;
        }
        entry = entry->next;
    }
    return 0;
}

tagNCOLTUPRGN *__fastcall NColTupInRegion(tagNCOLREGION *, unsigned int);
int __fastcall NColBlDominatesBl(unsigned int, unsigned int);
int __fastcall NColAllDefsSameMem(tagNCOLLIFETIME *, Tuple *);
char *__fastcall getmem(unsigned int, unsigned int);

// @ 0x100c7270 forced 0,1,2,3,4,5,6,7,8,37,38,9,10,11,20,21,22,23,24,25,26,27,28,29,31,32,33,34,35,36,12,18,13,15,16,17,19,14,30; frame align pad; cse L55#5 off; reg t497 edx; reg t500 edx; order 18 7 < 8 < 9 < 10 < 11 < 12 < 13
Tuple *__fastcall NColAttemptToSinkStore(Tuple *t, unsigned int tupNum, tagNCOLREGION *region, tagNCOLLIFETIME *life, Tuple *store)
{
    if (!tlsContext.optimizing || FWvmSafe)
        return t;

    if (store) {
        for (Tuple *d = store->dst; d; d = d->next) {
            if (d->kind == 2 && (d->sym->home->flags2 & 1))
                return t;
        }
    }

    unsigned blkNum = tlsContext.blockOf[tupNum];
    tagHOTZONE *zone = tlsContext.blocks[blkNum]->zone;
    if (!zone || NColZoneIsProblematic(zone))
        return t;

    unsigned firstTup = tlsContext.blockData[zone->firstBlock->number].firstTup;
    if (!NColTupInRegion(region, firstTup))
        return t;

    unsigned lastTup = tlsContext.blockData[zone->lastBlock->number + 1].firstTup - 1;

    for (tagNCOLREGION *r = life->regions; r; r = r->next) {
        for (RegionLoad *ld = r->loads; ld; ld = ld->next) {
            unsigned pos = ld->pos;
            if (ld->flags & 2)
                pos--;
            if (pos >= firstTup && pos <= lastTup)
                return t;
        }
    }

    for (ZoneExit *ex = zone->exits; ex; ex = ex->next) {
        unsigned exNum = ex->block->number;
        unsigned exEnd = tlsContext.blockData[exNum + 1].firstTup - 1;
        if ((tupNum > exEnd || !NColBlDominatesBl(blkNum, exNum)) && store && !NColAllDefsSameMem(life, store))
            return t;
        if (!NColTupInRegion(region, exEnd))
            return t;
    }

    tagBLOCK *b = zone->lastBlock->prev;
    while (b->number < 0)
        b = b->succs->target;

    Tuple *where = b->firstTup->next;
    if (where->kind != 0x1a)
        where = where->prev;

    if (store) {
        TupleRefs *node = (TupleRefs *)getmem(8, sizeof(TupleRefs));
        node->store = store;
        node->where = where;
        node->first = tlsContext.tuples[firstTup];
        node->end = tlsContext.tuples[lastTup];
        node->next = tlsContext.sinkList;
        tlsContext.sinkList = node;
    }

    return where;
}
