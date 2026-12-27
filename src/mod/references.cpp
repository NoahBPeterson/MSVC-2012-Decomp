#include "mod.h"

int SsrFree(tagSYMBOL *);

// @ 0x101ab470 exact
tagSYMLIST *ModGetCurrModSsrList(tagMOD *module)
{
    return module == g_103e81b4.value ? g_103e81a8.value : 0;
}

// @ 0x100f45b0 forced 0,3,4,1,2
int ModNewSymHasMoreMetaInfo(tagSYMBOL *oldSym, tagSYMBOL *newSym)
{
    return (newSym->flags & 0x200000) && !(oldSym->flags & 0x200000);
}

// @ 0x101b36d0 forced 0,2,3,1
void ModFreePendingNativeSymsReplacedByManaged()
{
    for (tagSYMLIST *p = g_103e81a0.value; p; p = p->next)
        SsrFree(p->symbol);
}

// @ 0x101b1c30 exact
void ModRemoveFromEeList(tagSYMBOL *sym)
{
    if (sym->eeLink) {
        *sym->eeLink = sym->eeNext;
        if (sym->eeNext)
            sym->eeNext->eeLink = sym->eeLink;
    }
    sym->eeNext = 0;
    sym->eeLink = 0;
}
