#include "func.h"
#include "context.h"
int EhSyncWalk(tagFUNC *, int);

// @ 0x100996c0 forced 0,1,4,6,5,2,3~; frame align pad
void EhSynchronousCleanup(tagFUNC *func)
{
    if ((func->flags & 0x200000) &&
        (!tlsContext.managed || (func->flags & 0x20) || !((int &)tlsContext.asynchronousEh)) &&
        EhSyncWalk(func, 0))
        EhSyncWalk(func, 1);
}
