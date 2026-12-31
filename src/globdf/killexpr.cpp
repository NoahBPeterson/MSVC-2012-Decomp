// Global data-flow: kill expressions that may reach a symbol.
#include "symbol.h"
#include "context.h"

void __fastcall GdfKillExprList(tagSYM *sym);

// @ 0x10194d50 forced 0,1,8,2,3,7~,4,5,6; shrinkwrap off
void __fastcall GdfKillExpr(tagSYM *a, tagSYM *b)
{
    if (a->generation == ((int &)tlsContext.generation))
        return;
    GdfKillExprList(a);
    tagSYM *head = a->base;
    if (head != b) {
        for (tagSYM *s = head; s; s = s->next) {
            if (s == a)
                continue;
            if (s->offset >= a->size + a->offset)
                continue;
            if (a->offset >= s->size + s->offset)
                continue;
            GdfKillExpr(s, head);
        }
    }
}
