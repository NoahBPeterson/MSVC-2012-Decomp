// build: ltcg /Ob1
#include "callgraph.h"
#include "fesymbol.h"
#include "symbol.h"
#include "bitvector.h"
#include "flowblocks.h"
#include "bottomup.h"
#include "context.h"

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
// Whether real values may be written (gs/realvalue.cpp), here so the linked build sees it writes no memory.
__declspec(noinline) bool BottomUpInformation::CanWriteRealValue()
{
    return CGnodes.value != 0 && tlsContext.tls_dd00 == 0;
}
void SbvOr(tagBV *, tagBV *);
void SbvFree(tagBV *);

int MscCanCollectInterProcRegInfo(tagFUNC *func);

tagBV *MscCollectUsedRegs(tagFUNC *func, int *status);

// @ 0x1016d510 forced 0,5,1,3,4,2; conv ?MscCollectUsedRegs@@YIPAUtagBV@@PAUtagFUNC@@PAH@Z dead=1; conv ?CanWriteRealValue@BottomUpInformation@@AAE_NXZ dead=0; frame align pad
void MscRecordInterProcRegInfo(tagFUNC *func)
{
    if (!MscCanCollectInterProcRegInfo(func))
        return;
    tagSYMBOL *sym = func->symbol;
    int status;
    tagBV *regs = MscCollectUsedRegs(func, &status);
    if (sym->node->bottomUp.get_ipKilledRegsBv()) {
        SbvOr(sym->node->bottomUp.get_ipKilledRegsBv(), regs);
        SbvFree(regs);
    } else {
        sym->node->bottomUp.set_ipKilledRegsBv(regs);
    }
}
