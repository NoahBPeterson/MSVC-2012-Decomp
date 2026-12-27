// Global data-flow: kill expressions that may reach a symbol.
#include "context.h"
struct tagSYM {
    char field_0[0xc];
    tagSYM *field_c;
    tagSYM *field_10;
    int field_14, field_18, field_1c, field_20;
    int field_24;
    int field_28;
    char field_2c[0x24];
    int field_50;
};

void __fastcall GdfKillExprList(tagSYM *sym);

// @ 0x10194d50 forced 0,1,8,2,3,7~,4,5,6; shrinkwrap off
void __fastcall GdfKillExpr(tagSYM *a, tagSYM *b)
{
    if (a->field_50 == ((int &)tlsContext.generation))
        return;
    GdfKillExprList(a);
    tagSYM *head = a->field_c;
    if (head != b) {
        for (tagSYM *s = head; s; s = s->field_10) {
            if (s == a)
                continue;
            if (s->field_28 >= a->field_24 + a->field_28)
                continue;
            if (a->field_28 >= s->field_24 + s->field_28)
                continue;
            GdfKillExpr(s, head);
        }
    }
}
