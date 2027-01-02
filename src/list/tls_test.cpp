// Functions using thread-local lister state.
#include "fleet/list_s050.h"
#include "context.h"

// @ 0x101cec20 exact
void LiMarkSymListed(tagSYMBOL *sym)
{
    if ((tagSYMBOL *)sym->module != ((tagSYMBOL *&)tlsContext.module)) return;
    if (!(sym->flags_36 & 1)) return;
    sym->flags_36 |= 4;
}
