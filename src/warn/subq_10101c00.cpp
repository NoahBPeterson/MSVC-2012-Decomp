// WrnPropagateOneLoop (warn.obj): propagate the reaching address sets of one natural loop.
// No 2005 source of this function; reconstructed from the listing and the neighbours in src/warn/.

struct tagBV;
struct tagBLOCK;
struct tagNATURALLOOP;

struct LoopBlock {
    tagBLOCK *block;                                // 0
    LoopBlock *next;                                // 4
};

struct ARC {
    ARC *nextOut;                                   // 0
    ARC *nextIn;                                    // 4
    tagBLOCK *source;                               // 8
    tagBLOCK *destination;                          // 0xc
    unsigned field_10;                              // 0x10
};

struct tagNATURALLOOP {
    tagNATURALLOOP *parent;                         // 0
    tagNATURALLOOP *inner;                          // 4
    tagNATURALLOOP *next;                           // 8
    LoopBlock *blocks;                             // 0xc
    char field_10[8];
    tagBV *field_18;                               // 0x18
};

struct tagBLOCK {
    tagBLOCK *next;                                // 0
    tagBLOCK *prev;                                // 4
    ARC *incoming;                                 // 8
    ARC *outgoing;                                 // 0xc
    char field_10[8];
    unsigned flags;                                // 0x18
    char field_1c[0x10];
    tagBV *field_2c;                               // 0x2c
    char field_30[8];
    tagBV *field_38;                               // 0x38
    tagBV *field_3c;                               // 0x3c
    char field_40[0x70];
    tagNATURALLOOP *loop;                          // 0xb0
};

struct tagBV {
    char field_0[4];
    unsigned char pool;                            // 4
};

enum tagMEMPOOL;
tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
void __fastcall SbvFreeList(tagBV *);
void __fastcall SbvFree(tagBV *);
void __fastcall SbvOr(tagBV *, tagBV *);
void __fastcall SbvCopy(tagBV *, tagBV *);
void __fastcall SbvAnd(tagBV *, tagBV *);
unsigned char __fastcall SbvCmp(tagBV *, tagBV *);
tagBV *__fastcall SbvCreateFrom(tagBV *);
int __fastcall WrnGetLoopMayNotIter(tagNATURALLOOP *);

// Whether `inner` is `outer` or lies somewhere inside it.
static __forceinline bool isInside(tagNATURALLOOP *inner, tagNATURALLOOP *outer)
{
    for (; inner; inner = inner->parent) {
        if (inner == outer)
            return true;
    }
    return false;
}

// result = a | b
static __forceinline void unite(tagBV *result, tagBV *a, tagBV *b)
{
    SbvCopy(result, a);
    SbvOr(result, b);
}

// @ 0x10101c00 forced 0,1,2,3,18,17,4,5,19,20,21,6,7,8,9,22,23,25,26,27,32,33,34,35,10,11,12,24,14,15,16,30,31,28,29,38,39,40,41,42,13,37/36; frame align on; speed off; counts entry=1000 bi@29.0=0:0:0 bi@81.0=0:2:0 fill
void __fastcall WrnPropagateOneLoop(tagNATURALLOOP *loop, int flag)
{
    for (tagNATURALLOOP *inner = loop->inner; inner != 0; inner = inner->next)
        WrnPropagateOneLoop(inner, !WrnGetLoopMayNotIter(inner));
    if (!flag) {
        tagBV *bv = BvAllocPbv((tagMEMPOOL)9);
        bv->pool = 9;
        loop->field_18 = bv;
        SbvFreeList(bv);
        return;
    }
    for (LoopBlock *item = loop->blocks; item != 0; item = item->next) {
        tagBLOCK *block = item->block;
        if (block->field_38 == 0) {
            tagBV *bv = BvAllocPbv((tagMEMPOOL)9);
            bv->pool = 9;
            block->field_38 = bv;
            block->field_3c = SbvCreateFrom(block->field_2c);
        }
    }
    tagBV *set = BvAllocPbv((tagMEMPOOL)9);
    set->pool = 9;
    tagBV *tmp = BvAllocPbv((tagMEMPOOL)9);
    tmp->pool = 9;
    int changed;
    do {
        changed = 0;
        for (LoopBlock *item = loop->blocks; item != 0; item = item->next) {
            tagBLOCK *block = item->block;
            SbvFreeList(set);
            int found = 0;
            for (ARC *arc = block->incoming; arc != 0; arc = arc->nextIn) {
                if (!(arc->field_10 & 1))
                    continue;
                tagBLOCK *src = arc->source;
                tagNATURALLOOP *from = src->loop;
                if (!from || !isInside(from, loop))
                    continue;
                if (from != loop && (arc->field_10 & 0x200))
                    continue;
                if (from != loop && from != block->loop && from->blocks->block == src) {
                    if (!found) {
                        unite(set, src->field_3c, from->field_18);
                        found = 1;
                    } else {
                        // The original does not use the union it has just made.
                        unite(tmp, src->field_3c, from->field_18);
                        SbvAnd(set, arc->source->field_3c);
                    }
                } else {
                    if (!found) {
                        SbvCopy(set, src->field_3c);
                        found = 1;
                    } else {
                        SbvAnd(set, src->field_3c);
                    }
                }
            }
            if (!SbvCmp(set, block->field_38)) {
                SbvCopy(block->field_38, set);
                unite(block->field_3c, set, block->field_2c);
                changed = 1;
            }
        }
    } while (changed);
    loop->field_18 = SbvCreateFrom(loop->blocks->block->field_3c);
    SbvFree(set);
    SbvFree(tmp);
}
