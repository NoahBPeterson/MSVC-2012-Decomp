// build: /Oi
// Metadata public-member name check (mdmiscw.obj).
#include "fleet/mdmiscw_s046.h"
#include <string.h>


// @ 0x101f79b0 exact
int WvmIsKnownPublicMember(tagCILMETASCOPE *scope, unsigned a, unsigned b)
{
    char *out;
    char *name = IMetaGetName(scope, b, &out);
    if (memcmp(out, "System.Object", 14) == 0) {
        int r1 = memcmp(name, "Equals", 7);
        if (r1 == 0)
            return 1;
        int r2 = memcmp(name, "GetType", 8);
        if (r2 == 0)
            return 1;
        int r3 = memcmp(name, "ToString", 9);
        if (r3 == 0)
            return 1;
        int r4 = memcmp(name, ".ctor", 6);
        if (r4 == 0)
            return 1;
    }
    int r5 = memcmp(out, "System.Console", 15);
    return r5 == 0;
}
