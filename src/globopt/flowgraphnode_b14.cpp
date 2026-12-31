// build: /O2
// GdfInitFlowGraphNode (globdf.obj), which the original's profile had compiled for speed. The layouts are the field
// offsets read off the disassembly.
#include "block.h"
#include "bitvector.h"
#include "context.h"

// The compiler's thread block; the thread-local offsets are relative to it.
char *__fastcall getmem(unsigned pool, unsigned bytes);

// One bit-vector set: at +0 the free-list link (or the first node), at +4 the
// pool it was taken from and the number of bits, packed.

class Tuple;


// The two levels a block's bit-vector flags are inherited through.
struct tagInner {
    tagBLOCK *owner;              // 0x00
    char pad_4[8];                // 0x04
    void *field_c;                // 0x0c
    char pad_10[8];               // 0x10
    unsigned flags;               // 0x18
    char pad_1c[0x14];            // 0x1c
    tagBV *bv_30;                 // 0x30
    char pad_34[0xc];             // 0x34
    tagBV *bv_40;                 // 0x40
    char pad_44[0x10];            // 0x44
    tagBV *bv_54;                 // 0x54
    char pad_58[8];               // 0x58
    tagBV *bv_60;                 // 0x60
    char pad_64[4];               // 0x64
    tagBV *bv_68;                 // 0x68
};

struct tagOuter {
    char pad_0[4];                // 0x00
    void *field_4;                // 0x04
    tagInner *field_8;            // 0x08
};

// ---- GdfInitFlowGraphNode ----

static __forceinline tagBV *NewBv()
{
    tagBV *bv = tlsContext.freeVectors[9];
    if (!bv)
        bv = (tagBV *)getmem(9, sizeof(tagBV));
    else {
        tlsContext.freeVectors[9] = bv->nextFree;
        bv->head = 0;
    }
    bv->pool = 9;
    return bv;
}

// @ 0x10127d70 forced 0,1,2,3,4,5,8,9,11,12,14,15,16,18,19,21,22,24,25,27,28,30,31,33,35,72,73,36,37,38,39,40,43,44,46,47,49,50,52,53,54,56,57,59,60,62,63,65,66,68,69,71,6,7,41,42/10,13,17,20,23,26,29,32,34,45,48,51,55,58,61,64,67,70; prio _phase$1 first; reg _outer$1 eax; shrinkwrap off
void __fastcall GdfInitFlowGraphNode(tagBLOCK *block, int phase)
{
    block->flags &= 0xffcfffff;
    if (phase & 1) {
        tagOuter *outer = (tagOuter *)block->incoming;
        if (outer && !outer->field_4 && outer->field_8 && outer->field_8->field_c &&
            !*(int *)outer->field_8->field_c && outer->field_8->owner == block) {
            tagInner *inner = outer->field_8;
            block->flags |= 0x100000;
            inner->flags |= 0x200000;
            block->field_2c = inner->bv_30;
            block->field_3c = inner->bv_40;
        } else {
            block->field_2c = NewBv();
            block->field_3c = NewBv();
        }
        block->field_24 = NewBv();
        block->field_28 = NewBv();
        block->field_30 = NewBv();
        block->field_34 = NewBv();
        block->field_38 = NewBv();
        block->field_40 = NewBv();
    } else {
        block->field_24 = 0;
        block->field_28 = 0;
        block->field_2c = 0;
        block->field_30 = 0;
        block->field_34 = 0;
        block->field_38 = 0;
        block->field_3c = 0;
        block->field_40 = 0;
    }
    if (phase & 4) {
        tagOuter *outer = (tagOuter *)block->incoming;
        if (outer && !outer->field_4 && outer->field_8 && outer->field_8->field_c &&
            !*(int *)outer->field_8->field_c && outer->field_8->owner == block) {
            tagInner *inner = outer->field_8;
            block->flags |= 0x100000;
            inner->flags |= 0x200000;
            block->field_50 = inner->bv_54;
            block->field_5c = inner->bv_60;
            block->field_64 = inner->bv_68;
        } else {
            block->field_50 = NewBv();
            block->field_5c = NewBv();
            block->field_64 = NewBv();
        }
        block->field_44 = NewBv();
        block->field_48 = NewBv();
        block->field_4c = NewBv();
        block->field_54 = NewBv();
        block->field_58 = 0;
        block->field_60 = NewBv();
        block->field_68 = NewBv();
    } else {
        block->field_44 = 0;
        block->field_48 = 0;
        block->field_4c = 0;
        block->field_50 = 0;
        block->field_54 = 0;
        block->field_58 = 0;
        block->field_5c = 0;
        block->field_60 = 0;
        block->field_68 = 0;
    }
}
