// Global optimiser walks over a loop's blocks and exit edges.
#include "context.h"
struct tagBV;

void __fastcall SbvFreeList(tagBV *bv);
void __fastcall SbvOr(tagBV *a, tagBV *b);
void __fastcall SbvCopy(tagBV *a, tagBV *b);
void __fastcall SbvAnd(tagBV *a, tagBV *b);

struct AlteredBlock {
    AlteredBlock *next;                          // +0
    char pad_4[0x48];                            // +4..+0x4b
    tagBV *bv_4c;                                // +0x4c
};
struct ExitBlock {
    char pad_0[0x60];
    tagBV *bv_60;                                // +0x60
};
struct LoopExit {
    ExitBlock *block;                            // +0
    LoopExit *next;                              // +4
};
struct tagLOOP {
    char pad_0[0x14];
    AlteredBlock *header;                        // +0x14
    AlteredBlock **stop;                         // +0x18
    char pad_1c[8];
    LoopExit *exits;                             // +0x24
};

// @ 0x1015ce40 exact
void __fastcall GoptCalcLoopAltered(tagLOOP *loop)
{
    SbvFreeList(tlsContext.tls_de14);
    AlteredBlock *b = loop->header;
    while (b != *loop->stop) {
        SbvOr(tlsContext.tls_de14, b->bv_4c);
        b = b->next;
    }
}

// @ 0x1015d140 forced 0,1,2,3,5,6,4; shrinkwrap off; reg t150 edx
void __fastcall GoptCalcLoopExitAvailOut(tagLOOP *loop)
{
    bool first = true;
    for (LoopExit *e = loop->exits; e; e = e->next) {
        tagBV *bv = e->block->bv_60;
        tagBV *out = tlsContext.tls_de30;
        if (first) {
            SbvCopy(out, bv);
            first = false;
        } else {
            SbvAnd(out, bv);
        }
    }
}
