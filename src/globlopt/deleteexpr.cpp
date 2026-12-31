// Removing an expression from the delete list and its users.
#include "symbol.h"
#include "tuple.h"

struct tagGOPTLIST;

unsigned char __fastcall LoptAddDeleteList(Tuple *t);
unsigned char __fastcall LoptIsInductionVariable(Tuple *t);
int __fastcall LoptHasMoreUses(Tuple *t, Tuple *list);
tagGOPTLIST *__fastcall GoptListRemove(tagGOPTLIST *list, void *t);

// @ 0x1015ec80 forced 0,1,2,3,5,7,8,9,12,13,6~,14,4,10,11; frame align pad; shrinkwrap off
void __fastcall LoptDeleteExpression(Tuple *t)
{
    if (t->opcode == 0x510 || !LoptAddDeleteList(t))
        return;
    Tuple *def = t->ud_link;
    Tuple *dst = def->kind == 0xc ? def->dst : 0;
    for (Tuple *src = t->src; src; src = src->next) {
        if (LoptIsInductionVariable(src)) {
            tagSYM *sym = src->sym;
            sym->uses = GoptListRemove(sym->uses, t);
        }
        if (dst && !Tuple::CmpLeafs(src, dst) && !LoptHasMoreUses(dst, t))
            LoptDeleteExpression(def);
    }
}
