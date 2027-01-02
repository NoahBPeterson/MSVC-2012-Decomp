// Updating a lifetime's liveness at its uses.
#include "ncollifetime.h"
#include "ncolranges.h"
#include "fleet/ncolor_internal_s003.h"
#include "fleet/ncolor_s003.h"
#include "context.h"

void NColReplaceLivenessBits(unsigned, unsigned, unsigned, unsigned);
void NColMergeTupleRegions(tagNCOLTUPRGN **, tagNCOLTUPRGN *, int);

// @ 0x10187060 exact
void NColUpdateLiveness(tagNCOLLIFETIME *dst, tagNCOLLIFETIME *src, int flag)
{
    unsigned dstBits = *(unsigned *)((char *)dst->sym + 0x38);
    unsigned srcBits = *(unsigned *)((char *)src->sym + 0x38);
    for (tagNCOLTUPRGN *u = src->ranges; u; u = u->next) {
        NColReplaceLivenessBits(tlsContext.blockOf[u->start], tlsContext.blockOf[u->end], srcBits, dstBits);
    }
    NColMergeTupleRegions(&dst->ranges, src->ranges, flag);
}
