#include "memory_args.h"
#include "context.h"

Tuple *CgiStringLengthMain(Tuple *, Tuple *[], int);

// @ 0x101508d0 forced 0,1,7/2,3,4,5,6; frame align pad; reg _t$1 ecx; reg t180 esi; reg t183 edx
Tuple *CgiStringLength(Tuple *t, Tuple *args[], int *)
{
    if (t->dst)
        return CgiStringLengthMain(t, args, t->intrinsic != 0xa7);
    if (tlsContext.profileMode == 1 && t->next->kind == 0x14 && t->next->opcode == 0x58f)
        return t->next->next;
    return t->next;
}
