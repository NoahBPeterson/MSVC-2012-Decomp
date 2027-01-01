// Walking the operand trees of a tuple: free the argument lists, check for a too-cheap CSE.
#include "symbol.h"
#include "tuple.h"


void __fastcall GoptRemove(Tuple *t);
void __fastcall GoptCheckTooCheapCse(Tuple *t);

void __fastcall GoptUnlinkAndFreeArgs(Tuple *t);

// @ 0x10111700 forced 0,5,1,2,3,4,6
void __fastcall GoptCheckTooCheapCseTree(Tuple *t)
{
    for (Tuple *a = t->src; a; a = a->next) {
        if (((1u << a->kind) & 6) != 0) {
            Tuple *sub = (Tuple *)((tagSYM *)a->sym)->def;
            if (sub)
                GoptCheckTooCheapCseTree(sub);
        }
    }
    GoptCheckTooCheapCse(t);
}
