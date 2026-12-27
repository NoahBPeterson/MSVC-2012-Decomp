#include "ssa.h"
#include "context.h"

// @ 0x101a05d0 forced reg _copy$1 edi; reg t142 eax; reg t141 eax
void CleanSsaAddToSetData(unsigned set, Tuple *t)
{
    unsigned s = set;
    Tuple *copy = Tuple::Copy(t, MEMPOOL_DEFAULT);
    copy->next = tlsContext.members[s];
    tlsContext.members[s] = copy;
}
