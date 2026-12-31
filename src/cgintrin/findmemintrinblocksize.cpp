// Computes the block size in bytes for a memory intrinsic tuple.
#include "tuple.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x101537b0 forced 0,1,2,5,3,4; reg size edi
unsigned __int64 __fastcall CgiFindMemIntrinBlockSizeInBytes(unsigned short op, Tuple *t, Tuple **const args)
{
    Tuple *count = args[2];
    unsigned __int64 size = 0;
    if (op > 0x97) {
        if (count->kind == 7)
            size = count->imm;
    } else if (count->kind == 7) {
        unsigned short elem = t->elem;
        _ReadWriteBarrier(); // Load the element width before sign extension.
        size = (__int64)(short)elem * count->imm;
    }
    return size;
}
