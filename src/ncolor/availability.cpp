// Which values are available in which physical registers.
#include "fleet/ncolor_internal_s003.h"
#include "context.h"

// @ 0x10222a20 exact
void NColTerminateAvailability(tagBV *bv, unsigned block)
{
    tagSBVNEXTPOS pos;
    unsigned long reg = SbvNextEx(bv, &pos);
    if (reg != (unsigned long)-1) {
        CContext *ctx = &tlsContext;
        do {
            tagNCOLBLOCKDATA *p = ((tagNCOLBLOCKDATA **&)ctx->tls_f658)[reg];
            if (p->field_8 == 0)
                p->field_8 = block;
            reg = SbvNextEx(0, &pos);
        } while (reg != (unsigned long)-1);
    }
}
