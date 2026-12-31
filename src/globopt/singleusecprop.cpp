// Single-use copy propagation definitions (globopt.obj).
#include "tuple.h"

struct tagGOPTLIST {
    tagGOPTLIST *next;                              // 0x00
    Tuple *tuple;                                   // 0x04
    Tuple *def;                                     // 0x08
};

struct tagSYM {
    char field_0[0x5c];
    tagGOPTLIST *uses;                              // 0x5c
    tagGOPTLIST *field_60;                          // 0x60
};

void __fastcall GoptListFree(tagGOPTLIST **list);
tagGOPTLIST *__fastcall GoptListPush(tagGOPTLIST *list, void *item);
tagGOPTLIST *__fastcall GoptListAddUnique(tagGOPTLIST *list, Tuple *item);
int __fastcall ItfTotalInterf(Tuple *a, Tuple *b);

// @ 0x101a7ba0 forced 0,2,8,10,11,3,9/1,4,5,6,7; frame align pad
void __fastcall GoptSingleUseCpropDef(tagSYM *sym, Tuple *def, Tuple *use, unsigned char unique)
{
    if (unique) {
        sym->uses = GoptListAddUnique(sym->uses, use);
        sym->uses->def = def;
        return;
    }
    for (tagGOPTLIST *n = sym->uses; n; n = n->next) {
        Tuple *t = n->tuple;
        if (!ItfTotalInterf(def, t->dst))
            t->field_25 = 0xb;
    }
    GoptListFree(&sym->uses);
    GoptListFree(&sym->field_60);
    if (use->opcode != 0x510)
        use->field_25 = 0xb;
    sym->uses = GoptListPush(sym->uses, use);
    sym->uses->def = def;
}
