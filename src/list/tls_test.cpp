// Functions using thread-local lister state.
#include "fleet/list_s050.h"
#include "context.h"

// @ 0x101cec20 exact
void LiMarkSymListed(tagSYMBOL *sym)
{
    if (sym->segment != ((tagSYMBOL *&)tlsContext.module)) return;
    if (!(sym->flags2 & 1)) return;
    sym->flags2 |= 4;
}
