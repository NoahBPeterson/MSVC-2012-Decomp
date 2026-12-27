// build: ltcg
// Handling the fold candidates of a lifetime.
#include "tuple.h"

struct tagSYM {
    char pad[0xc];
    tagSYM *home;                                   // 0xc
    char pad2[0x28];
    unsigned candidate;                             // 0x38
};

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    int field_4;
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;                              // 0x4
};

struct tagNCOLREGION {
    tagNCOLREGION *next;
    char pad[0xc];
    tagNCOLTUPRGN *ranges;                          // 0x10
    tagNCOLTUPNUMLIST *uses;                        // 0x14
    tagNCOLTUPNUMLIST *defs;                        // 0x18
    char pad2[8];
    unsigned start;                                 // 0x24
    unsigned end;                                   // 0x28
    char pad3[0xc];
    unsigned flags;                                 // 0x38
    int field_3c;
};

struct tagNCOLLIFETIME {
    char pad[8];
    tagNCOLREGION *regions;                         // 0x8
    char pad2[0xc];
    tagNCOLTUPNUMLIST *field_18;                    // 0x18
    tagNCOLTUPNUMLIST *field_1c;                    // 0x1c
    tagBV *field_20;                                // 0x20
    char pad3[0x1c];
    unsigned field_40;                              // 0x40
    char pad3b[8];
    unsigned flags;                                 // 0x4c
    char pad4[0xc];
};

struct tagNCOLUSEBENEFITS;

// Defined here so that the members keep the original's offsets in this file's own link.
struct AllocatorTls {
    char pad_0[0xf640];
    tagNCOLLIFETIME *candidates;                    // 0xf640
    char pad_f644[0x10];
    Tuple **tuples;                                 // 0xf654
};
__declspec(thread) AllocatorTls tls_0;

char *getmem(unsigned pool, unsigned size);
unsigned char SbvTestBit(tagBV *, unsigned long);
void NColRemoveUse(tagNCOLLIFETIME *, unsigned);
tagNCOLREGION *NColProcessCandidateRegion(tagNCOLLIFETIME *, tagNCOLREGION *, tagNCOLREGION *, tagNCOLUSEBENEFITS *, Tuple *, int);

// @ 0x10199090 forced 0,34,1,2,3,4,20,21,22,24,25,26,27,32,33,35,23,5,6,7,9,11,12,14,15,16,17,19,28,30,31,8,13,18,29/10; shrinkwrap off; slot _last$ -12; slot _position$ -8; slot _t$ -8
void NColHandleFolds(tagNCOLLIFETIME *life)
{
    tagNCOLREGION *prev = 0;
    for (tagNCOLREGION *region = life->regions; region; region = region->next) {
        tagNCOLREGION *cur = region;
        tagNCOLTUPNUMLIST *use = region->uses;
        if (use && (region->flags & 1)) {
            tagNCOLREGION *folded = 0;
            tagNCOLTUPRGN *last;
            do {
                unsigned position = use->position;
                if (SbvTestBit(life->field_20, position)) {
                    if (!folded) {
                        if (!region->defs) {
                            // Nothing defines the value here: the region itself becomes the folded one.
                            folded = region;
                            region->flags = 0;
                            cur = prev;
                            if (prev)
                                prev->next = region->next;
                            else
                                life->regions = region->next;
                        } else {
                            folded = (tagNCOLREGION *)getmem(8, sizeof(tagNCOLREGION));
                        }
                        folded->start = ~0u;
                        folded->end = 0;
                        last = 0;
                    }
                    tagNCOLTUPRGN *range = (tagNCOLTUPRGN *)getmem(8, sizeof(tagNCOLTUPRGN));
                    if (last)
                        last->next = range;
                    else
                        folded->ranges = range;
                    range->next = 0;
                    range->start = position;
                    range->end = position;
                    folded->start = position < folded->start ? position : folded->start;
                    folded->end = position > folded->end ? position : folded->end;
                    last = range;
                } else {
                    for (Tuple *t = tls_0.tuples[position]->src; t; t = t->next)
                        if (t->kind == KIND_REG)
                            NColRemoveUse(&tls_0.candidates[t->sym->home->candidate], position);
                }
                use = use->next;
            } while (use);
            if (folded) {
                if (folded != region) {
                    folded->uses = region->uses;
                    region->uses = 0;
                }
                NColProcessCandidateRegion(life, folded, 0, 0, 0, 0);
                folded->next = life->regions;
                life->flags |= 0x100;
                life->regions = folded;
            }
        }
        prev = cur;
    }
}

static void RemoveFromTupList(tagNCOLTUPNUMLIST **list, unsigned position)
{
    tagNCOLTUPNUMLIST *p;
    while ((p = *list) != 0 && p->position != position)
        list = &p->next;
    *list = (*list)->next;
}

// Here for the link to see that edx is left alone across the call; the function itself is in ncolor/removeuse2.cpp.
__declspec(noinline) void NColRemoveUse(tagNCOLLIFETIME *life, unsigned point)
{
    RemoveFromTupList(&life->field_18, point);
    RemoveFromTupList(&life->field_1c, point);
    if (point == life->field_40)
        life->field_40 = life->field_1c->position;
    for (tagNCOLREGION *r = life->regions; r; r = r->next) {
        tagNCOLTUPRGN *range;
        for (range = r->ranges; range; range = range->next)
            if (point >= range->start && point <= range->end)
                break;
        if (range) {
            RemoveFromTupList(&r->defs, point);
            return;
        }
    }
}
