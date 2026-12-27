// Global data-flow: killing lists of symbols.
#include "globopt.h"
#include "context.h"

void GdfKillSym(tagSYM *sym);

struct GdfSymList {
    GdfSymList *next;
    void *field_4;
    tagSYM *sym;
};

// @ 0x101c2c30 exact
void GdfKillSymList(tagSYM *sym)
{
    for (GdfSymList *p = (GdfSymList *)sym->field_3c; p; p = p->next)
        GdfKillSym(p->sym);
}

