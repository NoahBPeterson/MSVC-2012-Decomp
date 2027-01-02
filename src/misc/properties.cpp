// build: ltcg /Ob1
#include "callgraph.h"
#include "fesymbol.h"
#include "bottomup.h"
#include "flowblocks.h"

int MscCheckNoReturnBlock(tagBLOCK *);
void WrnNoReturn(tagFUNC *);

// @ 0x10084fd0 forced 0,2,1
void MscCheckNoReturn(tagFUNC *func)
{
    if (MscCheckNoReturnBlock(func->graph->last)) {
        func->symbol->entry->bottomUp.set_ipIsNoReturn(true);
        WrnNoReturn(func);
    }
}

// @ 0x10101b00 exact
unsigned BottomUpInformation::get_deadParamMap()
{
    if (CanReadRealValue())
        return deadParamMap;
    return 0;
}

// @ 0x1016d5d0 exact
tagBV *BottomUpInformation::get_ipKilledRegsBv()
{
    if (CanReadRealValue())
        return ipKilledRegsBv;
    return 0;
}

// The compiled setter only sets the bit, regardless of the argument.
// @ 0x101afc90 exact
void BottomUpInformation::set_ipIsNoReturn(bool)
{
    if (CanWriteRealValue())
        ipIsNoReturn = true;
}
