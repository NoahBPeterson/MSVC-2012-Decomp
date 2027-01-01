// Whether a leaf depends on something the loop changes and the unroller does not know.
#include "loop.h"
#include "block.h"
#include "tuple.h"
struct tagSYM;
struct tagPROBEINFO;
struct tagSYM { char field_0[0x18]; Tuple *def; char field_1c[0x1e]; unsigned short flags; };
struct tagTUPLIST { Tuple *instr; char field_4[0x10]; tagTUPLIST *next; };

int LurTupInModifiedList(tagTUPLIST *, Tuple *, int);
int LurTupIsPrimaryOrRenamableSecondary(Tuple *, tagLOOP *);
// @ 0x1008a4f0 forced 0,1,2,3,4,7,8,5,6,10,12,13,11,9; frame align pad
int LurHasUnknownLeaf(Tuple *t, tagLOOP *loop)
{
    int bit = 1 << t->kind;
    if (bit & 0x180 || bit & 0x18)
        return 0;
    if (bit & 6) {
        Tuple *def = t->sym->def;
        if (def) {
            for (Tuple *leaf = def->src; leaf; leaf = leaf->next)
                if (LurHasUnknownLeaf(leaf, loop))
                    return 1;
            return 0;
        }
    }
    if (LurTupIsPrimaryOrRenamableSecondary(t, loop))
        return 0;
    return LurTupInModifiedList(loop->lur->modified, t, 0);
}
