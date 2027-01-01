// Whether the tree that defines a leaf gives the same value on every trip of the loop.
#include "loop.h"
#include "block.h"
#include "symbol.h"
#include "tuple.h"
struct tagPROBEINFO;
struct tagSYMLINK { char field_0[0x10]; int field_10; };
struct tagTUPLIST { Tuple *instr; char field_4[0x10]; tagTUPLIST *next; };

int LurInvariantLeaf(tagLOOP *, Tuple *, Tuple *, int);
// @ 0x100871f0 forced 0,1,2,15,3,4,5,6,7,8,9,10,12,13,17,18,14,16,11; conv ?LurInvariantLeaf@@YIHPAUtagLOOP@@PAVTuple@@1H@Z dead=3
int LurInvariantTree(tagLOOP *loop, Tuple *t, int strict)
{
    Tuple *def = t->sym->def;
    if (def->dst->next || Tuple::QuerySideEffectHelper(def, 1))
        return 0;
    for (Tuple *leaf = def->src; leaf; leaf = leaf->next) {
        unsigned char kind = leaf->kind;
        int bit = 1 << kind;
        if ((bit & 0x60 || kind == 2) && leaf->props & 0x2100)
            return 0;
        if (bit & 6 && leaf->sym->def) {
            if (!LurInvariantTree(loop, leaf, strict))
                return 0;
        } else if (!(bit & 0x180)) {
            if (strict && kind == 6)
                return 0;
            if (!LurInvariantLeaf(loop, leaf, 0, 0))
                return 0;
        }
    }
    return 1;
}
