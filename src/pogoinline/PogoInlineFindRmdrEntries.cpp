// PGO inlining: find the remainder entries of a partial inline.

struct tagBV;
struct tagFLOWGRAPH;
struct tagBLOCK;

struct tagSBVNEXTPOS {
    unsigned char field_0[0xc];
};

struct tagBLOCKLIST {
    tagBLOCK *block;                                // +0
    tagBLOCKLIST *next;                             // +4
    int count;                                      // +8
};

// One out-edge of a block (the list at tagBLOCK::succ).
struct tagFGEDGE {
    tagFGEDGE *next;                                // +0
    char field_4[8];
    tagBLOCK *target;                               // +0xc
    char field_10[8];
    __int64 count;                                  // +0x18
};

struct tagPROBEOWNER {
    char field_0[8];
    int field_8;                                    // +8
    char field_c[8];
    unsigned char kind;                             // +0x14
};

struct tagBLOCKTAIL {
    char field_0[8];
    tagPROBEOWNER *owner;                           // +8
    char field_c[0xc];
    int field_18;                                   // +0x18
};

struct tagBLOCK {
    tagBLOCK *next;                                 // +0
    char field_4[8];
    tagFGEDGE *succ;                                // +0xc
    char field_10[8];
    unsigned flags;                                 // +0x18
    char field_1c[8];
    tagBLOCKTAIL *tail;                             // +0x24
    char field_28[0x90];
    int number;                                     // +0xb8
    char field_bc[0x14];
    __int64 weight;                                 // +0xd0
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                                // +0
};

struct tagPOGODATASET {
    char field_0[0x4c];
    int *entries;                                   // +0x4c
};

extern tagBLOCKLIST *g_103fa220;

char *__fastcall getmem(unsigned pool, unsigned size);
unsigned long __fastcall SbvCount(tagBV *bv);
tagBV *__fastcall SbvCreateFrom(tagBV *bv);
unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
void __fastcall SbvClrBit(tagBV *bv, unsigned long bit);
void __fastcall SbvFree(tagBV *bv);
unsigned char __fastcall FbvTestAndSetBit(tagBV *bv, unsigned long bit);
template<class T> T *__fastcall MscListNew(int, T **);

// Walk the blocks round the graph from blk to the one whose probe index is idx or idx - 1;
// return its taken edge (idx) or its fall-through edge (idx - 1).
static inline tagFGEDGE *FindBitEdge(tagFLOWGRAPH *fg, tagBLOCK *&blk, int idx)
{
    tagFGEDGE *e;
    for (;;) {
        for (; blk; blk = blk->next) {
            tagBLOCKTAIL *t = blk->tail;
            if (t->field_18 == 0) {
                int k = t->owner->field_8;
                k += t->owner->kind * 2;
                if (idx == k + 1) {
                    e = blk->succ;
                    if (e->target != blk->next)
                        e = e->next;
                    return e;
                }
                if (idx == k) {
                    e = blk->succ;
                    if (e->target == blk->next)
                        e = e->next;
                    return e;
                }
            }
        }
        blk = fg->first;
    }
}

// @ 0x10210890 open 97% left: k loads kind before field_8, list=0 stored with and not mov, MscListNew's junk arg still loads ecx, loop exit block placed after the back jump
tagBLOCKLIST *__fastcall PogoInlineFindRmdrEntries(tagFLOWGRAPH *fg, tagPOGODATASET *ds, tagBV *bv, tagBV *seen)
{
    ds->entries = (int *)getmem(0x14, SbvCount(bv) * 4);
    tagBLOCK *blk = fg->first;
    tagBLOCKLIST *q = 0;
    tagBLOCKLIST *list = q;
    unsigned n = 0;
    int junk; // never set: the original passes whatever is left in ecx to MscListNew
    tagBV *it = SbvCreateFrom(bv);
    tagSBVNEXTPOS pos;
    int idx = SbvNextEx(it, &pos);
    {
        while (idx != -1) {
            tagFGEDGE *e = FindBitEdge(fg, blk, idx);
            if (e->target->flags & 1) {
                SbvClrBit(bv, idx);
            } else {
                ds->entries[n++] = (int)e->count;
                tagBLOCK *tgt = e->target;
                if (!FbvTestAndSetBit(seen, tgt->number)) {
                    q = MscListNew<tagBLOCKLIST>(junk, &g_103fa220);
                    q->block = tgt;
                    q->next = list;
                    list = q;
                } else {
                    if (list) {
                        do {
                            if (q->block == tgt)
                                break;
                            q = q->next;
                        } while (q);
                    }
                }
                q->count += (int)(e->count * 100000000 / blk->weight);
                q = list;
            }
            idx = SbvNextEx(0, &pos);
        }
    }
    SbvFree(it);
    return q;
}
