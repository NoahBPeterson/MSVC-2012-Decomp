// Folds constants in the calls and branches of a function and rebuilds its flow graph when that changed it.
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagBLOCK { tagBLOCK *next; char field_4[0x14]; unsigned flags; Tuple *first; Tuple *last; };
struct BlockList { tagBLOCK *head; tagBLOCK *tail; };
struct tagFUNC { char field_0[8]; BlockList *blocks; char field_c[0x3c]; int firstLine; };

Tuple *GoptConstantFold(Tuple *, tagBLOCK *, tagFUNC *);
void GoptRebuildFlowGraph(tagFUNC *, unsigned char);
// @ 0x10061080 forced 0,1,2,3,4,8,9,10,11,12,14,5,6,7,13; frame align pad; reg t227 eax
void GoptSimpleConstantFoldFunc(tagFUNC *func)
{
    tagBLOCK *next;
    for (tagBLOCK *block = func->blocks->head; block; block = next) {
        next = block->next;
        if (!(block->flags & 0x2000000)) {
            Tuple *end = block->last;
            for (Tuple *t = block->first->next; t != end; t = tlsContext.nextTuple) {
                tlsContext.nextTuple = t->next;
                unsigned char kind = t->kind;
                if (kind == 0xc || kind == 0x12 || t->opcode == 0x550 && t->src->kind == 7)
                    GoptConstantFold(t, block, func);
            }
        }
    }
    if (tlsContext.rebuildGraph)
        GoptRebuildFlowGraph(func, 0);
}
