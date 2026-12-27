// Propagates the GS vulnerable flag across all candidate symbols overlapping the vulnerable set.
#include "context.h"
struct tagBV;

struct GsSym {
    char pad_00[0x3c];
    int vulnerable; // 0x3c
    int pad_40;
    tagBV *bv;      // 0x44
};

struct GsNode {
    GsNode *next;   // 0x00
    GsSym *sym;     // 0x04
};

unsigned char __fastcall SbvAnyCommon(tagBV *a, tagBV *b);

// @ 0x10053200 exact
void __fastcall GSPropagateVulnerable()
{
    for (GsNode *n = tlsContext.tls_f5e4; n; n = n->next) {
        GsSym *sym = n->sym;
        if (SbvAnyCommon(sym->bv, tlsContext.shadowParams))
            sym->vulnerable = 1;
    }
}
