// Updating a lifetime's liveness at its uses.
#include "fleet/ncolor_internal_s003.h"
#include "fleet/ncolor_s003.h"
#include "context.h"

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;                              // 0x0
    int field_4;
    unsigned field_8;                               // 0x8
    unsigned field_c;                               // 0xc
};

struct tagNCOLLIFETIME {
    char pad[4];
    void *field_4;                                  // 0x4
    char pad2[8];
    tagNCOLTUPRGN *field_10;                          // 0x10
};

void NColReplaceLivenessBits(unsigned, unsigned, unsigned, unsigned);
void NColMergeTupleRegions(tagNCOLTUPRGN **, tagNCOLTUPRGN *, int);

// @ 0x10187060 exact
void NColUpdateLiveness(tagNCOLLIFETIME *dst, tagNCOLLIFETIME *src, int flag)
{
    unsigned dstBits = *(unsigned *)((char *)dst->field_4 + 0x38);
    unsigned srcBits = *(unsigned *)((char *)src->field_4 + 0x38);
    for (tagNCOLTUPRGN *u = src->field_10; u; u = u->next) {
        NColReplaceLivenessBits(tlsContext.blockOf[u->field_8], tlsContext.blockOf[u->field_c], srcBits, dstBits);
    }
    NColMergeTupleRegions(&dst->field_10, src->field_10, flag);
}
