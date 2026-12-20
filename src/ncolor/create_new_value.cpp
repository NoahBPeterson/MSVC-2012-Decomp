// The overlap bit vectors of the physical registers (ncolor.obj): one sparse vector per register, holding the
// registers whose live ranges overlap it.
#include "../bitvect/storage.h"

enum tagMEMPOOL { MEMPOOL_NCOLOR = 5 };

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
tagSBV *__fastcall SbvAlloc(tagBV *bv);

struct NColOverlapNode {
    char pad_0[0x10];
    NColOverlapNode *next;                          // 0x10
    char pad_14[0xc];
    unsigned long reg;                              // 0x20
    int first;                                      // 0x24
    int last;                                       // 0x28
};

struct NColOverlapEntry {                           // 0x64 bytes
    char pad_0[0xc];
    NColOverlapNode *nodes;                         // 0xc
    char pad_10[0x14];
    int first;                                      // 0x24
    int last;                                       // 0x28
    char pad_2c[0x38];
};

struct NColThreadState {
    char pad_0[0x113ec];
    NColOverlapEntry *overlaps;                     // 0x113ec
};
extern __declspec(thread) NColThreadState tls_8;

class InitNColPhsyregOverlapsBvs {
public:
    static tagBV **create_new_value();
};

// @ 0x10188390 open 92% layout: SbvSetBit is inlined; the original threads the loop exit straight to the cold SbvAlloc block (profile block order) and keeps one more stack slot, this build re-tests the node and sets a flag
tagBV **InitNColPhsyregOverlapsBvs::create_new_value()
{
    tagBV **result = (tagBV **)getmem(MEMPOOL_NCOLOR, 0x5b0);
    char *state = (char *)&tls_8;
    __assume(state != 0);
    NColThreadState *ts = (NColThreadState *)state;
    tagBV **out = result;
    for (unsigned off = 0x64; off < 0x8e30; off += 0x64) {
        tagBV *bv = BvAllocPbv(MEMPOOL_NCOLOR);
        bv->pool = MEMPOOL_NCOLOR;
        NColOverlapEntry *entry = (NColOverlapEntry *)((char *)ts->overlaps + off);
        for (NColOverlapNode *n = entry->nodes; n; n = n->next) {
            if (entry == (NColOverlapEntry *)n)
                continue;
            if (entry->last >= n->first + n->last || n->last >= entry->first + entry->last)
                continue;
            unsigned long reg = n->reg;
            unsigned long first = reg & ~63u;
            tagSBV **link = &bv->head;
            tagSBV *s = bv->head;
            bool add = false;
            while (s) {
                if (s->firstBit >= first) {
                    add = s->firstBit != first;
                    break;
                }
                link = &s->next;
                s = s->next;
            }
            if (!s || add) {
                s = SbvAlloc(bv);
                s->firstBit = first;
                s->next = *link;
                *link = s;
            }
            s->bits |= BIT_masks[reg & 63];
        }
        *out++ = bv;
    }
    return result;
}
