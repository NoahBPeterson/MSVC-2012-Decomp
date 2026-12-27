// Mark the blocks of nested loops in the loop-altered bit set.
#include "globopt.h"
#include "context.h"

struct tagBV;
struct tagBLOCKLIST {
    char pad_0[4];
    tagBLOCKLIST *next;                         // +4
    tagBLOCK *block;                            // +8
};

struct LoopBlock {
    char pad_0[8];
    tagBLOCKLIST *blocks;                       // +8
    char pad_c[0x54 - 0xc];
    tagBV *altered;                             // +0x54
    char pad_58[0xac - 0x58];
    struct tagLOOP *owner;                      // +0xac
};

typedef struct tagLOOP {
    struct tagLOOP *field_0;                    // +0
    struct tagLOOP *field_4;                    // +4
    char pad_8[0x14 - 8];
    tagBLOCK *header;                           // +0x14
} Loop;

void __fastcall SbvOr(tagBV *a, tagBV *b);
void __fastcall SbvMinus(tagBV *a, tagBV *b);

// @ 0x101b2bf0 forced 0,1,7,2,3,4,5,10,8,9,6,11; counts entry=1000 bi@1.0=0:0:0 bi@9.0=0:0:0 fill; speed off; shrinkwrap off
void LoptNestedInit(Loop *loop, int flag)
{
    while (loop) {
        LoptNestedInit(loop->field_4, flag);
        LoopBlock *header = (LoopBlock *)loop->header;
        for (tagBLOCKLIST *e = header->blocks; e; e = e->next) {
            LoopBlock *b = (LoopBlock *)e->block;
            if (b->owner == loop) {
                if (flag)
                    SbvOr(b->altered, tlsContext.tls_ddb0);
                else
                    SbvMinus(b->altered, tlsContext.tls_ddb0);
            }
        }
        loop = loop->field_0;
    }
}
