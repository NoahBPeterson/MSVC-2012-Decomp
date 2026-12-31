// Lists the operands a loop writes, apart from its single-definition temporaries and invariant ones.
#include "tuple.h"
struct tagSYM;
enum tagMEMPOOL;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    Tuple *last;
};
struct tagLOOP;
struct tagEDGE;
struct tagBLOCK {
    tagBLOCK *next;
    int field_4;
    tagEDGE *preds;
    char field_c[0x10];
    Tuple *first;
    Tuple *last;
};
struct tagEDGE {
    int field_0;
    int field_4;
    tagBLOCK *block;
};
struct tagTUPLIST;
struct tagLOOPINFO {
    int field_0;
    char field_4[0x40];
    Tuple *primary;         // 0x44
    Tuple *variable;        // 0x48
    char field_4c[0x10];
    tagTUPLIST *modified;   // 0x5c
};
struct tagSEC;
struct tagLOOP {
    tagLOOP *next;
    tagLOOP *child;
    int field_8;
    int field_c;
    tagBLOCK *entry;        // 0x10
    tagBLOCK *head;         // 0x14
    tagBLOCK *tail;         // 0x18
    char field_1c[0x24];
    tagLOOPINFO *info;      // 0x40
    tagSEC *secondary;      // 0x44
    int field_48;
    unsigned char flags;    // 0x4c
};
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
