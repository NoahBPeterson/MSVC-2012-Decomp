// The single block every exit of a loop can jump to (lur.obj).
#include "lur.h"

// @ 0x101d2f60 exact
tagBLOCK *__fastcall LurMultiExitSingleTarget(tagLOOP *loop)
{
    BlockNest *target = 0;
    for (tagBLOCKLIST *e = loop->exits; e; e = e->next) {
        for (BlockNest *nest = (BlockNest *)e->block->outgoing; nest; nest = nest->next) {
            BlockNest *nested = nest->nested;
            if (nested->owner != loop) {
                if (!target)
                    target = nested;
                else if (target != nested)
                    return 0;
            }
        }
    }
    return (tagBLOCK *)target;
}
