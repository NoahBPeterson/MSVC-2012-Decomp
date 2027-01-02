// globdf.obj: queries over data-flow state.
#include "globdf.h"

// @ 0x100d71f0 forced 0,1,2,4,5,3
int GdfShouldIgnoreSymInAliveVarAnalysis(tagSYM *sym)
{
    tagSYM *a = (tagSYM *)sym->base_p;
    tagSYM *b = (tagSYM *)a->base_p;
    tagSYM *c;
    if (b->field_4 && (c = (tagSYM *)a->field_4) && (c->flags_20 & 0x400))
        return 1;
    return 0;
}
