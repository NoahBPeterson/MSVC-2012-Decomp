// Segment definition and end listing. The callbacks live in the per-thread
// dispatch table; returning a symbol unchanged means it is not ours to print.
#include "fleet/list_s050.h"
#include "context.h"

// @ 0x101d00b0 exact
tagSYMBOL *LiPrintSegDef(tagSYMBOL *sym, int)
{
    if (!sym) return tlsContext.segment;
    if ((tagSYMBOL *)sym->module != ((tagSYMBOL *&)tlsContext.module)) return sym;
    return tlsContext.tls_98a4->segdef(sym, 0);
}

// @ 0x101d00f0 exact
tagSYMBOL *LiPrintSegEnd(tagSYMBOL *sym)
{
    if (sym) {
        tagSYMBOL *seg = (tagSYMBOL *)sym->module;
        if (seg != ((tagSYMBOL *&)tlsContext.module) && seg) return sym;
    }
    return tlsContext.tls_98a4->segend(sym);
}
