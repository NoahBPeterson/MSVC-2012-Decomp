// Allocates the per-block count tables for annotating the flow graph and empties the region list.
#include "context.h"
char *getmem(unsigned, unsigned);
struct tagFUNC;
// @ 0x1020d6d0 forced frame align pad
void PogoFgPrepForAnnotation(tagFUNC *func, int flag)
{
    ((char * &)tlsContext.blockEntered) = getmem(8, tlsContext.blockCount * 4);
    ((char * &)tlsContext.blockLeft) = getmem(8, tlsContext.blockCount * 8);
    ((char * &)tlsContext.tls_1086c) = getmem(8, tlsContext.blockCount * 4);
    ((char * &)tlsContext.tls_10878) = getmem(8, tlsContext.blockCount * 8);
    ((char * &)tlsContext.tls_10870) = getmem(8, tlsContext.blockCount * 4);
    tlsContext.tls_10880 = 0;
}
