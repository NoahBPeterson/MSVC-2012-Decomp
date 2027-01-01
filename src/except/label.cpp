// Freeing an EH label from a function's label list (except.obj).
#include "fesymbol.h"
struct SehLabelNode {
    SehLabelNode *next;                                 // +0
    char pad[0x18];                                     // +4..+0x1b
    tagSYMBOL *a1;                                      // +0x1c
    tagSYMBOL *a2;                                      // +0x20
    tagSYMBOL *a3;                                      // +0x24
    tagSYMBOL *a4;                                      // +0x28
    tagSYMBOL *a5;                                      // +0x2c
    tagSYMBOL *a6;                                      // +0x30
    tagSYMBOL *a7;                                      // +0x34
};
struct tagFUNC { char pad[0x1c]; SehLabelNode *labels; };

// @ 0x10225ca0 exact
void __fastcall free_seh_label(tagFUNC *f, tagSYMBOL *s)
{
    for (SehLabelNode *p = f->labels; p; p = p->next) {
        if (p->a4 == s) p->a4 = 0;
        if (p->a5 == s) p->a5 = 0;
        if (p->a1 == s) p->a1 = 0;
        if (p->a2 == s) p->a2 = 0;
        if (p->a3 == s) p->a3 = 0;
        if (p->a6 == s) p->a6 = 0;
        if (p->a7 == s) p->a7 = 0;
    }
}
