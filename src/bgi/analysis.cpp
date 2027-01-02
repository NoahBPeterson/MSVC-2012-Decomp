// Analysis helpers from bgi.obj.
#include "fleet/bgi_s028.h"
#include "context.h"

// @ 0x101c8d40 exact
void SetProtected(_tag_NSYMLIST list)
{
    for (tagSYMLIST *p = list.head; p; p = p->next) {
        tagSYM *sym = SSGetBESym(p->symbol);
        if (!sym)
            continue;
        sym = SSGetBESym(p->symbol);
        if (!sym->sym)
            continue;
        sym->sym->field_3c = 1;
    }
}

// @ 0x101c8940 exact
int MaxAlignment(_tag_NSYMLIST *list)
{
    (void)list;
    int max = 0;
    tagSYMLIST *p = (tagSYMLIST *)tlsContext.unsafeLocals[1];
    for (; p; p = p->next) {
        int a = 1 << (p->symbol->field_40 >> 4);
        if (max <= a)
            max = a;
    }
    return max;
}

// @ 0x101c8df0 exact
int ShouldInsertGuard(tagSYMBOL *sym)
{
    tagSYMLIST *a = (tagSYMLIST *)tlsContext.unsafeLocals[1];
    tagSYMLIST *b = (tagSYMLIST *)tlsContext.unsafeLocals[2];
    if (sym == a->symbol || sym == b->symbol || sym == a->next->symbol)
        return 0;
    return 1;
}

// @ 0x101c5f00 exact
void CollectCatchObjects(tagSYMBOL *sym)
{
    if (sym->field_34 != 1)
        return;
    if ((sym->field_3f & 0xe) != 2)
        return;
    if (sym->flags != 0x800)
        return;
    InsertSymbol((_tag_NSYMLIST *)&(*(int *)tlsContext.unsafeLocals), sym);
}

// NextMaskFits (0x101c8a20) is in bgi/numzerobits_ltcg.cpp: it needs the whole-program link.
