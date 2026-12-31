// Remembering the indirect operands of a conditional move.
#include "block.h"
#include "tuple.h"
#include "context.h"
struct tagFUNC;
char *getmem(unsigned pool, unsigned size);



struct CmovIndir {
    CmovIndir *next;                                    // 0x00
    Tuple *tuple;                                       // 0x04
    tagBLOCK *block;                                    // 0x08
    int field_c;                                        // 0x0c
    unsigned char isSource;                             // 0x10
};

int SsaValidateCmovBlock(tagBLOCK *block, Tuple *move);

// @ 0x1009be20 forced 0,1,9,2,3,4,6,7,8,5; prio __tls_index last; prio __tls_array last
void SsaSearchCmovIndirs(tagFUNC *func, tagBLOCK *block, tagBLOCK *moveBlock, Tuple *branch)
{
    Tuple *move = moveBlock->last->ud_link;
    if (!Tuple::HasBranchLabel(branch) || !SsaValidateCmovBlock(moveBlock, move))
        return;
    Tuple *dst = move->dst;
    if (dst->kind == 6 && !(dst->operandFlags & 0x2000)) {
        CmovIndir *indir = (CmovIndir *)getmem(8, sizeof(CmovIndir));
        indir->tuple = dst;
        indir->isSource = 0;
        indir->block = block;
        indir->next = tlsContext.tls_114bc;
        tlsContext.tls_114bc = indir;
    }
    Tuple *src = move->src;
    if (src->kind == 6 && !(src->operandFlags & 0x2000)) {
        CmovIndir *indir = (CmovIndir *)getmem(8, sizeof(CmovIndir));
        indir->tuple = src;
        indir->isSource = 1;
        indir->block = block;
        indir->next = tlsContext.tls_114bc;
        tlsContext.tls_114bc = indir;
    }
}
