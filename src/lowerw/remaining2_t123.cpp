// Further lowerw.obj helpers. Best-effort source with notes where codegen differs.
#include "corsig.h"
#include "fesymbol.h"
#include "bitvector.h"
#include "fleet/lowerw_s007.h"
#include <string.h>
#include <malloc.h>

// @ 0x101f2c10 exact
int __fastcall WvmCorsigsAreSame(tagCORSIG *a, tagCORSIG *b)
{
    if (!a && !b)
        return 1;
    if (!a || !b)
        return 0;
    unsigned n = a->length;
    if (n != (unsigned)b->length)
        return 0;
    unsigned char *pa = a->data;
    unsigned char *pb = b->data;
    for (unsigned i = 0; i < n; ++i) {
        if (pa[i] != pb[i])
            return 0;
    }
    return 1;
}

