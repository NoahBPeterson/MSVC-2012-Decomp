#include "context.h"
struct tagFUNC;
enum SSACLASS;
void SsaResetRenameStacks(SSACLASS);
void SsaLoptRename(tagFUNC *, int, SSACLASS);
void SsaRealloc(int, int);
void SsaGoptPushEntry(tagFUNC *, SSACLASS);
void SsaGoptOptimize(tagFUNC *, int, SSACLASS);

// The assertion keeps the two reads of the size apart (src/include/accessors.h).
static __forceinline int RenameStackSize(int *size)
{
    __assume(size != 0);
    return *size;
}

// @ 0x1005ff00 forced 0,2,1; conv ?SsaGoptOptimize@@YIXPAUtagFUNC@@HW4SSACLASS@@@Z dead=1; reg _func$1 ebx; reg _cls$1 esi; frame align pad; order 0 19 < 20
void SsaGoptRename(tagFUNC *func, int n, SSACLASS cls)
{
    tlsContext.tls_1145c = func;
    SsaResetRenameStacks(cls);
    SsaLoptRename(func, n, cls);
    tlsContext.tls_114e4 = 1;
    if (RenameStackSize(&tlsContext.phiCount) >= tlsContext.tls_114a8 / 2)
        SsaRealloc(RenameStackSize(&tlsContext.phiCount), 0);
    SsaResetRenameStacks(cls);
    SsaGoptPushEntry(func, cls);
    SsaGoptOptimize(func, 0, cls);
}
