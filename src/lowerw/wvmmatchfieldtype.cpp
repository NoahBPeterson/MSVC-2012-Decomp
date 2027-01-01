// build: /Oi
// Field type signature matching (lowerw.obj).
#include "fesymbol.h"
#include "fleet/lowerw_s007.h"
#include <string.h>

tagCORSIG *__fastcall ModGetCorSig(tagSYMBOL *, int);
unsigned long __fastcall IMetaSkipSigModifier(const unsigned char *, unsigned long);


// @ 0x101f3cd0 forced frame align pad
int __fastcall WvmMatchFieldType(tagSYMBOL *a, tagSYMBOL *b)
{
    unsigned char *sa = (a->flags_20 & 0x2000000) ? (unsigned char *)ModGetCorSig(a, 0) : 0;
    unsigned char *sb = (b->flags_20 & 0x2000000) ? (unsigned char *)ModGetCorSig(b, 0) : 0;
    if (!sa || !sb)
        return 0;
    if (a == b)
        return 1;
    unsigned la = *(unsigned *)sa;
    unsigned lb = *(unsigned *)sb;
    unsigned char *pa = sa + 4;
    unsigned char *pb = sb + 4;
    unsigned skip = IMetaSkipSigModifier(pa, la);
    pa += skip;
    la -= skip;
    skip = IMetaSkipSigModifier(pb, lb);
    pb += skip;
    lb -= skip;
    if (la != lb)
        return 0;
    return memcmp(pa, pb, la) == 0;
}
