// Loop and liveness helpers of the global-register pass.
#include "loop.h"

struct tagBV;

struct tagSYM {
    char pad_0[8];
    union { int field_8; unsigned char byte_8; };
    char pad_c[0x2c];
    tagBV *field_38;
    tagSYM *field_3c;
};


void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);

// @ 0x101c3a20 exact
void GrgUpdateLoopRefs(tagLOOP *loop, tagSYM *sym)
{
    if (!sym->field_38 || sym->byte_8 == 0xd)
        return;
    tagSYM *inner = sym->field_3c;
    if (inner)
        sym = inner;
    do {
        SbvSetBit(loop->field_38, *(unsigned int *)sym->field_38);
        loop = loop->parent;
    } while (loop);
}
