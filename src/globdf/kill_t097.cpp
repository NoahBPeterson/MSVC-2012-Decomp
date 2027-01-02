// Global data-flow: killing lists of symbols.
#include "globopt.h"
#include "context.h"

// @ 0x101c2c50 exact
void GdfNoteDeadStore(Tuple *t)
{
    if (tlsContext.inLoop)
        tlsContext.loopStoreDied = 1;
    tlsContext.storeDied = 1;
}
