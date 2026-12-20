// build: ltcg
// Sinking a store to a hot zone's entry: the store's destination must not be volatile, the zone must not be problematic,
// no use of the lifetime may fall in the zone, and every block that has to see the store must be in the region.
#include "fleet/tuple_s003.h"

struct tagNCOLREGION;
struct tagNCOLLIFETIME;
struct tagHOTZONE;

// What a leaf's symbol points at: only the flag the check reads.
struct SymInfo {
    char pad_0[0xa];
    unsigned char flags;                            // 0xa
};
struct SymLeaf {
    char pad_0[0xc];
    SymInfo *info;                                  // 0xc
};

struct tagBLOCK {
    char pad_0[0xc];
    tagBLOCK *field_c;                              // 0xc
    char pad_10[0xc];
    Tuple *first;                                   // 0x1c
    char pad_20[0x94];
    tagHOTZONE *zone;                               // 0xb4
    int cluster;                                    // 0xb8
};

// A use of a value in the list of a lifetime entry.
struct NCOLENTRYUSE {
    NCOLENTRYUSE *next;                             // 0x0
    char pad_4[0x10];
    unsigned position;                              // 0x14
    char pad_18[4];
    unsigned char flags;                            // 0x1c
};

// An entry of a lifetime's or a zone's list: the block it is about, the next entry, the uses.
struct NCOLENTRY {
    tagBLOCK *block;                                // 0x0
    NCOLENTRY *next;                                // 0x4
};

// The uses the lifetime has, chained at 0.
struct NCOLLIFEUSES {
    NCOLLIFEUSES *next;                             // 0x0
    char pad_4[0x1c];
    NCOLENTRYUSE *list;                             // 0x20
};

struct tagHOTZONE {
    char pad_0[0xc];
    tagBLOCK *entry;                                // 0xc
    tagBLOCK **exit;                                // 0x10
    NCOLENTRY *entries;                             // 0x14
};

struct tagNCOLLIFETIME {
    char pad_0[8];
    NCOLLIFEUSES *uses;                             // 0x8
};

struct DdsListNode {
    DdsListNode *next;                              // 0
    Tuple *tuple;                                   // 4
    Tuple *where;                                   // 8
    Tuple *first;                                   // 0xc
    Tuple *end;                                     // 0x10
};

struct BlockData {
    char pad_0[0x24];
    unsigned start;                                 // 0x24
    char pad_28[0x34 - 0x28];                       // the array is strided 0x34
};

extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) BlockData *tls_f648;
extern __declspec(thread) tagBLOCK **tls_f64c;
extern __declspec(thread) unsigned *tls_f650;
extern __declspec(thread) Tuple **tls_f654;
extern __declspec(thread) DdsListNode *tls_f6d4;
extern int FWvmSafe;

// A stand-in that reads its argument and leaves ecx alone: the original calls the real one and goes on with the zone in ecx.
__declspec(noinline) int NColZoneIsProblematic(tagHOTZONE *zone)
{
    return zone->pad_0[0];
}
void *NColTupInRegion(tagNCOLREGION *, unsigned);
int NColBlDominatesBl(unsigned, unsigned);
int NColAllDefsSameMem(tagNCOLLIFETIME *, Tuple *);
char *__fastcall getmem(unsigned pool, unsigned size);

// @ 0x100c7270 open 96% frame: the original has a 4-byte padding slot (sub esp,0x20; the link's alignment decision) and lays the lifetime's use scan and the cluster-walk out of line after the epilogue; the node fill reloads the tls_f654 table twice and builds the node in edx.
Tuple *__fastcall NColAttemptToSinkStore(Tuple *result, unsigned pos, tagNCOLREGION *region, tagNCOLLIFETIME *life,
                                          Tuple *store)
{
    if (!tls_dcf4 || FWvmSafe)
        return result;
    if (store) {
        for (Tuple *d = store->dst; d; d = d->next)
            if (d->kind == 2 && (((SymLeaf *)d->field_24)->info->flags & 1))
                return result;
    }
    unsigned blockNo = tls_f650[pos];
    tagHOTZONE *zone = tls_f64c[blockNo]->zone;
    if (!zone)
        return result;
    if (NColZoneIsProblematic(zone))
        return result;
    unsigned first = tls_f648[zone->entry->cluster].start;
    if (!NColTupInRegion(region, first))
        return result;
    unsigned last = tls_f648[(*zone->exit)->cluster + 1].start - 1;
    for (NCOLLIFEUSES *n = life->uses; n; n = n->next) {
        for (NCOLENTRYUSE *u = n->list; u; u = u->next) {
            unsigned p = u->position;
            if (u->flags & 2)
                p--;
            if (p >= first && p <= last)
                return result;
        }
    }
    for (NCOLENTRY *e = zone->entries; e; e = e->next) {
        unsigned cluster = e->block->cluster;
        unsigned endPos = tls_f648[cluster + 1].start - 1;
        bool check = true;
        if (pos <= endPos) {
            if (NColBlDominatesBl(blockNo, cluster) || !store)
                check = false;
            else if (!NColAllDefsSameMem(life, store))
                return result;
        }
        if (check && !NColTupInRegion(region, endPos))
            return result;
    }
    tagBLOCK *exit = *zone->exit;
    while (exit->cluster < 0)
        exit = exit->field_c->field_c;
    Tuple *t = exit->first->next;
    if (t->kind != KIND_LABEL)
        t = t->prev;
    if (store) {
        DdsListNode *node = (DdsListNode *)getmem(8, 0x14);
        node->tuple = store;
        node->where = t;
        node->first = tls_f654[first];
        node->end = tls_f654[last];
        node->next = tls_f6d4;
        tls_f6d4 = node;
    }
    return t;
}
