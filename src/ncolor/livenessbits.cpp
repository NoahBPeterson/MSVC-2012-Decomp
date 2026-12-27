// Transfer two liveness bits across a range of blocks.
#include "context.h"
struct tagBV;
unsigned char SbvTransferSetBit(tagBV *, unsigned long, unsigned long);

struct BlockData {
    tagBV *field_0;                                 // 0x0
    tagBV *field_4;                                 // 0x4
    char pad[0x34 - 0x8];
};

// @ 0x101870e0 forced shrinkwrap off
void NColReplaceLivenessBits(unsigned start, unsigned end, unsigned from, unsigned to)
{
    for (unsigned i = start; i <= end; ++i) {
        BlockData *block = &tlsContext.blockData[i];
        SbvTransferSetBit(block->field_0, from, to);
        SbvTransferSetBit(block->field_4, from, to);
    }
}
