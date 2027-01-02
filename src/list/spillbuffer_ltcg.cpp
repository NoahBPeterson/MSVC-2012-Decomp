// Miscellaneous lister free functions (whole-program link preserves ecx across SSGetClosedListerBuffer).
// build: ltcg
#include "fleet/list_s050.h"

extern LISTER_BUFFER *g_lister_standin;
extern volatile int g_lister_sink;

__declspec(noinline) LISTER_BUFFER *__fastcall SSGetClosedListerBuffer(tagSYMBOL *sym)
{
    (void)sym;
    g_lister_sink = 1;
    return g_lister_standin;
}

// @ 0x101d0900 exact
void LiSpillBuffer(tagSYMBOL *sym)
{
    if (sym->kind != 4) return;
    if (!(sym->flags_3b & 0x8000)) return;
    LISTER_BUFFER *b = SSGetClosedListerBuffer(sym);
    if (!b) return;
    b = SSGetClosedListerBuffer(sym);
    b->Spill();
}
