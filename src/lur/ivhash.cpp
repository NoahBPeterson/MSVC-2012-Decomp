// Set the visited bit on every symbol reached from the IV rename hash.
#include "tuple.h"
#include "context.h"

struct VisitedSym {
    char pad_0[0xa];                                // 0x0
    unsigned char flags_a;                          // 0xa
};

struct IvHashNode {
    char pad_0[0xc];
    VisitedSym *sym;                                // 0xc
    IvHashNode *next;                               // 0x10
};

// @ 0x1004b0f0 forced 0,1,5,6,2,3,4
void __fastcall LurSetIvHashVisited(int value)
{
    for (unsigned i = 0; i < 0x40; ++i) {
        for (IvHashNode *p = ((IvHashNode **)tlsContext.tls_f0dc)[i]; p; p = p->next) {
            unsigned char bit = (unsigned char)((value & 1) * 2);
            p->sym->flags_a = (p->sym->flags_a & 0xfd) | bit;
        }
    }
}
