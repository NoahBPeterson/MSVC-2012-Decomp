// build: ltcg
// The whole-program link knows CleanSsa never reads its second argument, so the call site leaves edx alone.
#include <stddef.h>
#include "context.h"

struct tagFUNC;

#pragma pack(push, 1)
#pragma pack(pop)

void __fastcall SsaSetContainingBlocks(tagFUNC *func);
void __fastcall SsaPeepIterations(tagFUNC *func);
void __fastcall PpSsaCombineStores(tagFUNC *func);
void __fastcall CleanSsa(tagFUNC *func, int arg);
void __fastcall PpSsaDeadStores(tagFUNC *func);

void __fastcall CleanSsaBegin(tagFUNC *);
void __fastcall CleanSsaCollectLocalInfo(tagFUNC *);
void __fastcall CleanSsaComputeGlobalInfo(tagFUNC *);
void __fastcall CleanSsaOpt(tagFUNC *);
void __fastcall CleanSsaEnd(tagFUNC *);

// Its body is here so that the LTCG link sees that the second argument is not read.
void __fastcall CleanSsa(tagFUNC *func, int)
{
    CleanSsaBegin(func);
    CleanSsaCollectLocalInfo(func);
    CleanSsaComputeGlobalInfo(func);
    CleanSsaOpt(func);
    CleanSsaEnd(func);
}

// @ 0x1007ce80 exact
void __fastcall SsaPeeps(tagFUNC *func, int arg)
{
    tlsContext.tls_11cc4 = 1;
    SsaSetContainingBlocks(func);
    SsaPeepIterations(func);
    PpSsaCombineStores(func);
    CleanSsa(func, 0);
    PpSsaDeadStores(func);
    (void)arg;
}
