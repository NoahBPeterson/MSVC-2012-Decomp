// build: ltcg
// The late global-optimisation pipeline.
#include "tuple.h"
#include "context.h"

struct tagFUNC;

enum tagMEMPOOL { POOL_8 = 8, POOL_13 = 13 };
void __fastcall freemem(tagMEMPOOL);

void __fastcall LgoTrackZero(tagFUNC *);
void __fastcall LmdBegin(tagFUNC *, int);
void __fastcall SsaOptimize(tagFUNC *, int, int, int, int, int, int);
void __fastcall SsaPrunePhis(tagFUNC *);
void __fastcall LgoOptimizeBackward(tagFUNC *, int);
void __fastcall SsaPeeps(tagFUNC *, int);
void __fastcall LgoInitValueTable(tagFUNC *);
void __fastcall LgoInitFgDead(tagFUNC *);
void __fastcall LgoClearCodeVisited(tagFUNC *);
void __fastcall LgoDeadCode(tagFUNC *);
void __fastcall LgoDelete(tagFUNC *);
void __fastcall SsaOptimizeEnd(tagFUNC *);
void __fastcall LmdEnd(tagFUNC *, int);

// @ 0x1007bac0 forced conv ?SsaOptimize@@YIXPAUtagFUNC@@HHHHHH@Z dead=5; conv ?LgoDeadCode@@YIXPAUtagFUNC@@@Z dead=0; conv ?LmdBegin@@YIXPAUtagFUNC@@H@Z dead=1; conv ?LgoOptimizeBackward@@YIXPAUtagFUNC@@H@Z dead=1; conv ?SsaPeeps@@YIXPAUtagFUNC@@H@Z dead=1; conv ?LmdEnd@@YIXPAUtagFUNC@@H@Z dead=1
void __fastcall LateGlobalOptimize(tagFUNC *func, int a2, int a3, int a4)
{
    freemem(POOL_8);
    tlsContext.tls_ed08 = 0;
    LgoTrackZero(func);
    LmdBegin(func, a2);
    tlsContext.tls_ed24 = 1;
    // volatile, twice: the original stores both before it reads the first one back for the call.
    *(volatile int *)&tlsContext.line = 0;
    SsaOptimize(func, 0, 1, *(volatile int *)&tlsContext.tls_ed24, 0, (int)func, 0);
    tlsContext.line = 0;
    SsaPrunePhis(func);
    tlsContext.line = 0;
    LgoOptimizeBackward(func, a2);
    tlsContext.line = 0;
    SsaPeeps(func, a2);
    tlsContext.line = 0;
    LgoInitValueTable(func);
    LgoInitFgDead(func);
    LgoClearCodeVisited(func);
    LgoDeadCode(func);
    LgoDelete(func);
    freemem(POOL_13);
    SsaOptimizeEnd(func);
    LmdEnd(func, a2);
    freemem(POOL_8);
}
