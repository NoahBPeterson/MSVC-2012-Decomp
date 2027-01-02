#include "stacklocals.h"
#include "context.h"

struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYM *sym;
};
struct Overlay {
    int offset;
    int field_4;
    tagSYMLIST *members;
    Overlay *next;
};

tagSYMLIST *StkGetOverlayedSyms(tagSYM *);

// @ 0x1008fba0 forced 0,3,4,1,2,6,7,5
int StkIsOverlayedWithAddrTakenSyms(tagSYM *sym)
{
    for (tagSYMLIST *p = StkGetOverlayedSyms(sym); p; p = p->next)
        if (p->sym->flags & 2)
            return 1;
    return 0;
}

// @ 0x10194fa0 forced 0,5,1,3,4,6,2
void StkUpdateOverlayOffsets(int, int)
{
    for (Overlay *p = tlsContext.tls_11500; p; p = p->next) {
        tagSYM *sym = p->members->sym;
        p->offset = sym->kind == 3 ? sym->offset_2c : sym->location->offset_18;
    }
}
