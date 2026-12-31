// Lowering: removing an argument tuple that is no longer live.
// This file declares its own Tuple to give the static callee its public name.
#include "tuple.h"
#include "context.h"
struct tagSYMBOL;
struct tagSYM {
    char field_0[4];
    tagSYMBOL *symbol;
    char field_8[4];
    tagSYM *root;
};


// @ 0x101a0ad0 forced 0,1,5,2,3,4; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; cse L7#6 off; reg t141 ecx; reg t142 ecx; reg t143 ecx
bool LoRemoveArgIfDead(Tuple *t)
{
    if (!tlsContext.forwardedSym)
        return false;
    Tuple *src = t->src;
    if (!((1 << src->kind) & 6))
        return false;
    if (src->sym->root->symbol != tlsContext.forwardedSym)
        return false;
    Tuple::Remove(t, 0);
    return true;
}
