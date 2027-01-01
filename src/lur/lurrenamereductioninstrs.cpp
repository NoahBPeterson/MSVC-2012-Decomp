// Gives the copies of a reduction their own temporary and returns it.
#include "loop.h"
#include "block.h"
#include "symbol.h"
#include "tuple.h"
enum tagMEMPOOL { POOL_NONE };
struct tagPROBEINFO;
struct tagSYMLINK { char field_0[0x10]; int field_10; };
struct tagTUPLIST { Tuple *instr; char field_4[0x10]; tagTUPLIST *next; };

int LurSymsEqual(tagSYM *, tagSYM *);
void SymPromoteTmpvar(tagSYM *, int);
// @ 0x101ac190 forced 0,1,2,3,6,7,8,11,12,13,14,4,5,9,10; frame align pad
Tuple *LurRenameReductionInstrs(Tuple *list, Tuple *reduction)
{
    Tuple *dst = reduction->dst;
    tagSYM *sym = dst->sym;
    Tuple *tmp = Tuple::MakeTmpVar(dst->type);
    SymPromoteTmpvar(tmp->sym, 1);
    for (Tuple *t = list; t; t = t->next)
        if (t->flags & 1) {
            Tuple *next;
            for (Tuple *leaf = t->src; leaf; leaf = next) {
                next = leaf->next;
                if (leaf->kind == 2 && LurSymsEqual(leaf->sym, sym))
                    Tuple::ReplaceSrc(t, leaf, Tuple::Copy(tmp, POOL_NONE));
            }
            for (Tuple *leaf = t->dst; leaf; leaf = next) {
                next = leaf->next;
                if (leaf->kind == 2 && LurSymsEqual(leaf->sym, sym))
                    Tuple::ReplaceDst(t, leaf, Tuple::Copy(tmp, POOL_NONE));
            }
        }
    return tmp;
}
