// Managed (MSIL) argument and signature handling in mdmiscw.obj.
#include "fleet/mdmiscw_s046.h"

// @ 0x101f7f30 exact
int WvmParamIsDirectSubstCandidate(tagSYMBOL *sym, int n)
{
    if (n > 8)
        return 0;
    return (1 << (n - 1)) & ((WvmSubstFlags *)sym->node)->bits;
}

// @ 0x101f72f0 forced frame align pad
void WvmFixLocalCorSigs(tagFUNC *a, tagFUNC *b)
{
    tagSYMBOL *sa = *(tagSYMBOL **)a;
    tagSYMBOL *sb = *(tagSYMBOL **)b;
    if (*(int *)((char *)sa + 8) != *(int *)((char *)sb + 8)) {
        void **sub = *(void ***)((char *)b + 8);
        WvmFixLocalCorSigsTups(a, b, *(Tuple **)((char *)*sub + 0x1c));
    }
}
