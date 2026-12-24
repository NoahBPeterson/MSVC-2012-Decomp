// Pogo value probes: walking tuple lists and copying switch data.
#include "fleet/pogovalop_s059.h"

void __fastcall PogoValCopySwitch(Tuple *a, Tuple *b);

// @ 0x1021d8d0 forced frame align pad
void __fastcall PogoValTupCopy(Tuple *dst, Tuple *src)
{
    for (; dst; dst = dst->next, src = src->next) {
        if (dst->kind == 0x13)
            PogoValCopySwitch(dst, src);
    }
}
