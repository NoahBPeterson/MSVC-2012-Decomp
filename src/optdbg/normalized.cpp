// CDbgInfoGenerator offset helpers (optdbg.obj).
#include "fleet/optdbg_s038.h"

namespace OptDbg {

// @ 0x101dcd10 exact
tagSYM *CDbgInfoGenerator::GetPreRenameSymbol(tagSYM *sym)
{
    tagSYM *a = sym->root;
    tagSYM *b = (tagSYM *)a->field_4;
    if (!b)
        return sym;
    // Volatile: each kind test re-reads the byte through the pointer.
    volatile unsigned char *kind = (volatile unsigned char *)&sym->field_8;
    while (*kind != 7) {
        if (*kind == 8)
            return sym;
        tagSYM *c = *(tagSYM **)((char *)b + 0x37);
        if (!c)
            return sym;
        if (c != c->root)
            return c;
        b = (tagSYM *)c->field_4;
        kind = (volatile unsigned char *)&c->field_8;
    }
    return sym;
}

// @ 0x101dcce0 exact
long CDbgInfoGenerator::GetNormalizedSymbolOffset(tagSYM *sym)
{
    tagSYM *s = GetPreRenameSymbol(sym);
    long total = s->offset - s->root->offset;
    while (s != s->root) {
        s = s->root;
        total += s->offset - s->root->offset;
    }
    return total;
}

} // namespace OptDbg
