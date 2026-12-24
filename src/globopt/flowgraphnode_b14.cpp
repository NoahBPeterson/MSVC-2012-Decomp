// build: /O2
// GdfInitFlowGraphNode (globdf.obj), which the original's profile had compiled for speed. The layouts are the field
// offsets read off the disassembly.

// The compiler's thread block; the thread-local offsets are relative to it.
extern __declspec(thread) unsigned char tls_0[0x13000];

char *__fastcall getmem(unsigned pool, unsigned bytes);

// One bit-vector set: at +0 the free-list link (or the first node), at +4 the
// pool it was taken from and the number of bits, packed.
struct tagBV {
    union { tagBV *nextFree; void *head; void *field_0; };
    union {
        struct { int pool : 8; unsigned bitCount : 24; };
        int field_4;
        unsigned char field_4b;
    };
};

class Tuple;

struct tagBLOCK {
    tagBLOCK *next;                // 0x00
    tagBLOCK *prev;                // 0x04
    void *field_8;                 // 0x08  (a bit vector here, an inherit record in GdfInitFlowGraphNode)
    tagBV *outgoing;               // 0x0c
    char field_10[8];              // 0x10..0x17
    unsigned flags;                // 0x18
    Tuple *marker;                 // 0x1c  (first tuple)
    Tuple *last;                   // 0x20  (last tuple)
    tagBV *bv_24;                  // 0x24
    tagBV *bv_28;                  // 0x28
    tagBV *bv_2c;                  // 0x2c
    tagBV *bv_30;                  // 0x30
    tagBV *bv_34;                  // 0x34
    tagBV *bv_38;                  // 0x38
    tagBV *bv_3c;                  // 0x3c
    tagBV *bv_40;                  // 0x40
    tagBV *bv_44;                  // 0x44
    tagBV *bv_48;                  // 0x48
    tagBV *bv_4c;                  // 0x4c
    tagBV *bv_50;                  // 0x50
    tagBV *bv_54;                  // 0x54
    tagBV *bv_58;                  // 0x58
    tagBV *bv_5c;                  // 0x5c
    tagBV *bv_60;                  // 0x60
    tagBV *bv_64;                  // 0x64
    tagBV *bv_68;                  // 0x68
    char field_6c[0x40];           // 0x6c..0xab
    void *loop;                    // 0xac
};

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

// [tls_0 + 0x5ec] is the free list of pool 9 sets (tls_5c8[9]).
static __forceinline tagBV *NewBv()
{
    tagBV *bv = *(tagBV **)(&tls_0[0x5ec]);
    if (!bv)
        bv = (tagBV *)getmem(9, sizeof(tagBV));
    else {
        *(tagBV **)(&tls_0[0x5ec]) = bv->nextFree;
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
        tagOuter *outer = (tagOuter *)block->field_8;
        if (outer && !outer->field_4 && outer->field_8 && outer->field_8->field_c &&
            !*(int *)outer->field_8->field_c && outer->field_8->owner == block) {
            tagInner *inner = outer->field_8;
            block->flags |= 0x100000;
            inner->flags |= 0x200000;
            block->bv_2c = inner->bv_30;
            block->bv_3c = inner->bv_40;
        } else {
            block->bv_2c = NewBv();
            block->bv_3c = NewBv();
        }
        block->bv_24 = NewBv();
        block->bv_28 = NewBv();
        block->bv_30 = NewBv();
        block->bv_34 = NewBv();
        block->bv_38 = NewBv();
        block->bv_40 = NewBv();
    } else {
        block->bv_24 = 0;
        block->bv_28 = 0;
        block->bv_2c = 0;
        block->bv_30 = 0;
        block->bv_34 = 0;
        block->bv_38 = 0;
        block->bv_3c = 0;
        block->bv_40 = 0;
    }
    if (phase & 4) {
        tagOuter *outer = (tagOuter *)block->field_8;
        if (outer && !outer->field_4 && outer->field_8 && outer->field_8->field_c &&
            !*(int *)outer->field_8->field_c && outer->field_8->owner == block) {
            tagInner *inner = outer->field_8;
            block->flags |= 0x100000;
            inner->flags |= 0x200000;
            block->bv_50 = inner->bv_54;
            block->bv_5c = inner->bv_60;
            block->bv_64 = inner->bv_68;
        } else {
            block->bv_50 = NewBv();
            block->bv_5c = NewBv();
            block->bv_64 = NewBv();
        }
        block->bv_44 = NewBv();
        block->bv_48 = NewBv();
        block->bv_4c = NewBv();
        block->bv_54 = NewBv();
        block->bv_58 = 0;
        block->bv_60 = NewBv();
        block->bv_68 = NewBv();
    } else {
        block->bv_44 = 0;
        block->bv_48 = 0;
        block->bv_4c = 0;
        block->bv_50 = 0;
        block->bv_54 = 0;
        block->bv_58 = 0;
        block->bv_5c = 0;
        block->bv_60 = 0;
        block->bv_68 = 0;
    }
}
