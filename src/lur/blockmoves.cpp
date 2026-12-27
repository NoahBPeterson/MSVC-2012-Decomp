// Checks whether any queued block-move candidate is valid for the given loop.
#include "context.h"
struct tagLOOP;
class Tuple;

struct tagCONS_CELL {
    Tuple *tuple;             // 0x00
    int pad_04;               // 0x04
    tagCONS_CELL *next; // 0x08
};

int __fastcall LurBlockCandidateValid(Tuple *t, tagLOOP *loop);

// @ 0x10178380 forced 0,1,4,6,2,3,5; reg t170 eax; frame align pad
int __fastcall LurGenerateBlockMoves(tagLOOP *loop)
{
    while (tlsContext.tls_efc4) {
        if (LurBlockCandidateValid(tlsContext.tls_efc4->tuple, loop))
            return 1;
        tlsContext.tls_efc4 = tlsContext.tls_efc4->next;
    }
    return 0;
}
