// Building the operand list of an inlined call out of the actual arguments.
#include "inl_b226.h"

struct tagSYMBOL {
    int field_0;
    char *name;                                         // 0x04
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                                       // 0x1c
};
struct tagBLOCKLIST {
    tagBLOCK *block;
    tagBLOCKLIST *next;
};
struct tagTUPLELIST {
    Tuple *tuple;
    tagTUPLELIST *next;
};
struct tagRESTRICT;

extern TupleType g_103e7a80;
extern TupleType g_103e7a84;

char *getmem(unsigned pool, unsigned size);
int WrnUpdateMarklist(tagTUPLELIST **list, Tuple *t, Tuple *other);
int WrnLookforCrossPtrSuccessPath(Tuple *t, tagBLOCKLIST **blocks);

// @ 0x100baf10 forced 0,1,2,3,11,12,13,21,14,15,22,16,17,18,19,6,7,10,4,20~,8,9,23,24,25,27,28,29,30,31,32,33,34,26,5/35,36,37,38,39; counts entry=1000 bi@1.0=0:0:0 fill; speed off; reg _starts$1 ecx; spill t401; prio _def$1 24; csplit _mask
Tuple *CreateOpInlineArg(Tuple *call, tagTUPLELIST **marks)
{
    Tuple *result = 0;
    unsigned count = 1;
    for (Tuple *arg = call->src->next; arg; arg = arg->next, count++) {
        Tuple *def = arg->sym->def;
        bool added = false;
        if (def->opcode == 0x57a) {
            Tuple::UnlinkSrc(call, arg);
            Tuple::RemoveDst(def, def->dst);
        } else {
            for (Tuple *src = def->src; src; src = src->next) {
                if (!(KindIs(src, 6) || src->kind == KIND_ADDR))
                    continue;
                tagSYM *base = src->sym->base;
                if (!base->base->symbol || !base->symbol->name || base->kind != 4)
                    continue;
                if (!result) {
                    result = Tuple::MakeInstr(0x52b, g_103e7a84, 0, 0);
                    result->field_3c = -1;
                    for (unsigned i = count; i > 1; i--)
                        Tuple::AppendSrc(result, Tuple::MakeIntConst(g_103e7a80, 0));
                    WrnUpdateMarklist(marks, def, result);
                }
                Tuple::AppendSrc(result, def->src);
                added = true;
                if (src->kind == KIND_ADDR && result->field_3c == -1) {
                    tagBLOCKLIST *blocks;
                    if (WrnLookforCrossPtrSuccessPath(def, &blocks)) {
                        tagTUPLELIST *starts = 0;
                        for (tagBLOCKLIST *b = blocks; b; b = b->next) {
                            tagTUPLELIST *start = (tagTUPLELIST *)getmem(0, sizeof(tagTUPLELIST));
                            start->tuple = b->block->first->next;
                            start->next = starts;
                            starts = start;
                        }
                        result->field_3c = (int)starts;
                        tagTUPLELIST *mark = (tagTUPLELIST *)getmem(8, sizeof(tagTUPLELIST));
                        mark->tuple = result;
                        mark->next = *marks;
                        *marks = mark;
                    }
                }
            }
            if (added)
                continue;
        }
        if (result)
            Tuple::AppendSrc(result, Tuple::MakeIntConst(g_103e7a80, 0));
    }
    return result;
}
