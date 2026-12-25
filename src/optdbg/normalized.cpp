// CDbgInfoGenerator offset helpers (optdbg.obj).
#include "fleet/optdbg_s038.h"

namespace OptDbg {

// @ 0x101dcd10 exact
tagSYM *CDbgInfoGenerator::GetPreRenameSymbol(tagSYM *sym)
{
    tagSYM *a = sym->field_c;
    tagSYM *b = (tagSYM *)a->field_4;
    if (!b)
        return sym;
    // Volatile: each kind test re-reads the byte through the pointer.
    volatile unsigned char *kind = sym->field_8;
    while (*kind != 7) {
        if (*kind == 8)
            return sym;
        tagSYM *c = *(tagSYM **)((char *)b + 0x37);
        if (!c)
            return sym;
        if (c != c->field_c)
            return c;
        b = (tagSYM *)c->field_4;
        kind = c->field_8;
    }
    return sym;
}

// @ 0x101dcce0 exact
long CDbgInfoGenerator::GetNormalizedSymbolOffset(tagSYM *sym)
{
    tagSYM *s = GetPreRenameSymbol(sym);
    long total = s->field_28 - s->field_c->field_28;
    while (s != s->field_c) {
        s = s->field_c;
        total += s->field_28 - s->field_c->field_28;
    }
    return total;
}

} // namespace OptDbg
