// SEH/SSA functions still being worked on.
#include "ssa_seh.h"
#include "fleet/warn_s075.h"

// The original calls BvAllocPbv with a tagMEMPOOL enum, not the int overload
// declared in warn_s075.h.  Give the enum overload so the call binds to
// ?BvAllocPbv@@YIPAUtagBV@@W4tagMEMPOOL@@@Z (0x10126710).
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };
extern "C++" tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);

tagREGION *__fastcall SsaFindContainingSehTry(Tuple *t);       // findcontainingsehtry.cpp
int __fastcall SsaOptimizeWriteThru(Tuple *t, Tuple *unused, Tuple *arg, int flag); // seh.cpp

// @ 0x101e5560 forced frame align pad
void __fastcall SsaSehMarkWriteThru(unsigned long bit, tagREGION *r)
{
    if (!r->writeThru) {
        tagBV *bv = BvAllocPbv((tagMEMPOOL)0x1b);
        bv->data[0] = 0x1b;
        r->writeThru = bv;
    } else if (SbvTestBit(r->writeThru, bit)) {
        return;
    }
    SbvSetBit(r->writeThru, bit);
    for (tagREGIONLIST *p = r->regions; p; p = p->next)
        SsaSehMarkWriteThru(bit, p->region);
}

