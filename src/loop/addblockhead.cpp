#include "block.h"
struct LoopBlock {
    tagBLOCK *block;
    LoopBlock *next;
    int field_8;
};
struct tagNATURALLOOP {
    char field_0[0xc];
    LoopBlock *blocks;
};
char *getmem(unsigned pool, unsigned size);

// Puts a block in front of the loop's blocks.
// @ 0x101882f0 exact
void LpAddBlockToBlockListHead(tagNATURALLOOP *loop, tagBLOCK *block)
{
    LoopBlock *entry = (LoopBlock *)getmem(3, sizeof(LoopBlock));
    entry->field_8 = 0;
    entry->block = block;
    entry->next = loop->blocks;
    loop->blocks = entry;
    block->loop_b0 = loop;
}
