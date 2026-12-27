#include "pogopdb.h"

// @ 0x10216f10 exact
tagSYMBOL * __fastcall PogoGetVCallSymbol(unsigned int id)
{
    unsigned int symId = g_103fa24c.value[id];
    tagSYMBOL *sym = PogoCgMapPogoSymIdToSsr(symId);
    if (sym && sym->field_34 == 4 && (sym->field_3b & 0x8000))
        return sym;
    return 0;
}
