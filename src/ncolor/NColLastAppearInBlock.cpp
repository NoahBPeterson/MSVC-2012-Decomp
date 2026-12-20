// The last position in a block at which a region appears.
#include "fleet/ncolor_s003.h"

struct NColTls { char pad[0xf650]; unsigned *blockOf; };   // blockOf: the number of the block a tuple is in
extern __declspec(thread) volatile NColTls tls_0;

// @ 0x101b0950 open 86% layout: the original keeps the second loop body out of line after the return (profile block order) and spills the region from a copy in edx; the build inlines the loop and spills ecx
unsigned NColLastAppearInBlock(tagNCOLREGION *region, unsigned block)
{
    unsigned last = 0;
    for (NCOLUSE *use = region->uses; use; use = use->next) {
        unsigned position = use->position;
        unsigned b = tls_0.blockOf[position];
        if (b > block)
            break;
        if (b < block)
            continue;
        last = position;
    }
    NCOLUSE *use = (NCOLUSE *)region->field_14;
    while (use) {
        unsigned position = use->position;
        unsigned b = tls_0.blockOf[position];
        if (b > block)
            break;
        if (b == block && position > last)
            last = position;
        use = use->next;
    }
    return last;
}
