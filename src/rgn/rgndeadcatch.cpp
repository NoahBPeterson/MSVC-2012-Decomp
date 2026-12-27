// Takes a catch region that can never run out of its try region, and drops the try region when it has no catch left.
#include "context.h"
struct tagREGION {
    char field_0[0x10];
    tagREGION *parent;
    char field_14[0x14];
    int catchCount;
    tagREGION **catches;
    char field_30[0x2c];
    unsigned flags;
};
void RgnPreOrderTraversal(tagREGION *, void (*)(tagREGION *));
void RgnSetAsKilled(tagREGION *);
void RgnMovTupsToParentRegion(tagREGION *);
// @ 0x101e41f0 exact
void RgnDeadCatch(tagREGION *region)
{
    tagREGION *parent = region->parent;
    if (parent->catchCount > 0) {
        int i;
        for (i = 0; i < parent->catchCount; i++)
            if (parent->catches[i] == region)
                break;
        for (; i < parent->catchCount - 1; i++)
            parent->catches[i] = parent->catches[i + 1];
        parent->catchCount--;
    }
    CContext *state = &tlsContext;
    __assume(state != 0);
    state->tls_11408 = parent->parent;
    if (!parent->catchCount) {
        RgnPreOrderTraversal(parent, RgnMovTupsToParentRegion);
        parent->flags &= ~1;
    }
    RgnPreOrderTraversal(region, RgnSetAsKilled);
}
