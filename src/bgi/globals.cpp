// Deciding which globals and locals the /GS instrumentation protects.
#include "fleet/bgi_s028.h"

void CollectUnsafeGlobal(tagSYMBOL *sym);

// @ 0x101c3c10 exact
void AnalyzeGlobal(tagSYMBOL *sym)
{
    if (sym->field_34 == 1)
        CollectUnsafeGlobal(sym);
}

// @ 0x101c5c30 exact
unsigned CeilDiv(unsigned value, unsigned)
{
    unsigned q = value >> 3;
    if (value & 7)
        ++q;
    return q;
}

// @ 0x101c5c40 exact
void ChangeSymDef(tagSYM *sym, Tuple *t)
{
    for (tagSYMBOL *p = sym->sym; p; p = p->field_10_symbol)
        p->offset = (int)t;
}

// @ 0x101c8860 exact
int IsUnsafeLocal(tagSYM *sym)
{
    tagSYMBOL *s = sym->sym;
    return s->kind_8 == 4 && s->field_3c != 0;
}

// @ 0x101c8840 exact
int IsUnsafeGlobal(tagSYM *sym)
{
    tagSYMBOL *s = sym->sym;
    int result = 0;
    unsigned char k = s->kind_8;
    if ((k == 8 || k == 7) && s->field_3c != result)
        result = 1;
    return result;
}

// @ 0x101c8820 exact
int IsTemp(tagSYM *sym)
{
    tagSYMBOL *s = sym->sym;
    tagSYM *info = (tagSYM *)s->name_04;
    return !info || info->field_35 == 0x26;
}

// @ 0x101c8780 exact
int IsObjectParam(tagSYM *sym)
{
    tagSYMBOL *s = sym->symbol;
    return (*(unsigned *)&s->field_3b & 0x1f) == 6 && !(s->flags & 0x40000000);
}
