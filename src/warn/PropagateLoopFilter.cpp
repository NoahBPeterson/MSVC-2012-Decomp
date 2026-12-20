// Propagates the warning state through every loop, then drops the per-block bit vectors.
struct tagBV;
struct tagFUNC;
struct tagBLOCK;
struct tagLOOP;

struct tagLOOPBLOCK {
    tagBLOCK *block;                                // 0x00
    tagLOOPBLOCK *next;                             // 0x04
};

struct tagBLOCK {
    int field_0[14];
    tagBV *bvA;                                     // 0x38
    tagBV *bvB;                                     // 0x3c
};

struct tagLOOP {
    int field_0;
    int field_4;
    tagLOOP *next;                                  // 0x08
    tagLOOPBLOCK *blocks;                           // 0x0c
};

struct tagFUNC {
    int field_0[5];
    tagLOOP *loops;                                 // 0x14
};

int __fastcall WrnGetLoopMayNotIter(tagLOOP *loop);
void __fastcall WrnPropagateOneLoop(tagLOOP *loop, int flag);
void __fastcall SbvFreeList(tagBV *bv);
void __fastcall BvFreePbv(tagBV *bv);

// @ 0x10105730 open 93% layout: profile block order (cold free paths moved out of line, loop tests inverted) and ecx kept live across SbvFreeList (whole-program knowledge) so the reload of the field is missing
void __fastcall PropagateLoopFilter(tagFUNC *func)
{
    for (tagLOOP *loop = func->loops; loop; loop = loop->next)
        WrnPropagateOneLoop(loop, WrnGetLoopMayNotIter(loop) == 0);

    for (tagLOOP *loop = func->loops; loop; loop = loop->next) {
        for (tagLOOPBLOCK *n = loop->blocks; n; n = n->next) {
            tagBLOCK *b = n->block;
            if (b->bvA) {
                SbvFreeList(b->bvA);
                BvFreePbv(b->bvA);
            }
            if (b->bvB) {
                SbvFreeList(b->bvB);
                BvFreePbv(b->bvB);
            }
            b->bvA = 0;
            b->bvB = 0;
        }
    }
}
