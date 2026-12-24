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

static __forceinline tagTUPLELIST *Push(unsigned pool, Tuple *t, tagTUPLELIST *next)
{
    tagTUPLELIST *node = (tagTUPLELIST *)getmem(pool, sizeof(tagTUPLELIST));
    node->tuple = t;
    node->next = next;
    return node;
}

// @ 0x100baf10 open 91% other: whole body, not tuned yet: registers and block order
Tuple *CreateOpInlineArg(Tuple *call, tagTUPLELIST **marks)
{
    Tuple *result = 0;
    unsigned count = 1;
    for (Tuple *arg = call->src->next; arg; arg = arg->next, count++) {
        bool added = false;
        Tuple *def = arg->sym->def;
        if (def->opcode == 0x57a) {
            Tuple::UnlinkSrc(call, arg);
            Tuple::RemoveDst(def, def->dst);
        } else {
            for (Tuple *src = def->src; src; src = src->next) {
                if (!(KindIn(src->kind, 6) || src->kind == KIND_ADDR))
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
                        for (tagBLOCKLIST *b = blocks; b; b = b->next)
                            starts = Push(0, b->block->first->next, starts);
                        result->field_3c = (int)starts;
                        *marks = Push(8, result, *marks);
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
