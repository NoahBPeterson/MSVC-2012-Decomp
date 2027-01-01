// Lists the operands a loop writes, apart from its single-definition temporaries and invariant ones.
#include "loop.h"
#include "block.h"
#include "symbol.h"
#include "tuple.h"
enum tagMEMPOOL;
struct tagPROBEINFO;
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagEDGE;
struct tagEDGE {
    int field_0;
    int field_4;
    tagBLOCK *block;
};
struct tagTUPLIST;
struct tagSEC;
struct tagTUPLIST {
    tagTUPLIST *next;
    Tuple *tuple;
};
enum tagMEMPOOL { POOL_0 };
char *getmem(unsigned pool, unsigned size);
int LurInvariantDst(tagLOOP *loop, Tuple *dst);
int LurTupInModifiedList(tagTUPLIST *list, Tuple *t, int exact);
// @ 0x10049c70 forced 0,1,12,2,3,4,5,6,10,11,7,8,9,13,14,15; frame align pad
void LurCollectModified(tagLOOP *loop)
{
    tagTUPLIST *list = 0;
    for (tagBLOCK *block = loop->head; block != loop->tail->next; block = block->next)
        for (Tuple *t = block->first->next; t != block->last; t = t->next)
            if (t->flags & 1)
                for (Tuple *dst = t->dst; dst; dst = dst->next) {
                    if ((1 << dst->kind & 6) && dst->sym->def)
                        continue;
                    if (LurInvariantDst(loop, dst) || LurTupInModifiedList(list, dst, 1))
                        continue;
                    tagTUPLIST *entry = (tagTUPLIST *)getmem(22, sizeof(tagTUPLIST));
                    Tuple *copy = Tuple::Copy(dst, POOL_0);
                    entry->next = list;
                    entry->tuple = copy;
                    list = entry;
                }
    loop->info->modified = list;
}
