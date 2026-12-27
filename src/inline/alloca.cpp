// Checks that an alloca in a callee makes inlining unsafe.
#include "context.h"
struct tagFUNC;
struct tagSYMBOL {
    char pad_0[0x5c];
    int flags;
};

// @ 0x10095c10 forced 0,1,9/2,4,5,6,7,8,3
int __fastcall InlAllocaRelatedChecks(tagFUNC *f, tagSYMBOL *s, int a, int b, int d)
{
    if (a == 0)
        return 1;
    if (d & 4)
        return 0;
    if (tlsContext.profileMode == 2 || (s->flags & 0x80)) {
        if (!(d & 2))
            return b == 0;
    }
    if (!(s->flags & 0x2000))
        return 0;
    return b == 0;
}
