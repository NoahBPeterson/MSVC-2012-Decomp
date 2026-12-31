#include "block.h"
struct LoopBlock {
    tagBLOCK *block;
    LoopBlock *next;
    int field_8;
};
struct tagNATURALLOOP {
    char field_0[0xc];
    LoopBlock *blocks;
    int field_10;
    tagBLOCK *field_14;
};
char *getmem(unsigned pool, unsigned size);

// A loop that has only its header block so far.
// @ 0x10188090 exact
void LpInitializeLoop(tagNATURALLOOP *loop, tagBLOCK *header, tagBLOCK *other)
{
    LoopBlock *entry = (LoopBlock *)getmem(3, sizeof(LoopBlock));
    entry->block = header;
    loop->blocks = entry;
    loop->field_14 = other;
    header->loop_b0 = loop;
}
