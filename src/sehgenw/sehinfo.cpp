// Push a new SEH scope.
#include "context.h"
class Tuple;
struct tagSEHINFO {
    tagSEHINFO *field_0;
    int field_4;
    tagSEHINFO *next;         // +8
    char pad[0x34];
    unsigned char flags;      // +0x40
};
void __fastcall TCFnewNode(void);

// @ 0x101f97b0 exact
void __fastcall TCFpushSEH(tagSEHINFO *node)
{
    TCFnewNode();
    tagSEHINFO *p = tlsContext.clauses;
    p->field_4 = 3;
    p = tlsContext.clauses;
    p->field_0 = node;
}

// Find the enclosing SEH try or handler.
// @ 0x101f9750 exact
tagSEHINFO *__fastcall TCFenclosingSEHTryOrHandler(void)
{
    tagSEHINFO *p = tlsContext.clauses;
    while (p) {
        if (p->field_4 == 3)
            return p->field_0;
        p = p->next;
    }
    return 0;
}

// @ 0x101f9720 exact
tagSEHINFO *__fastcall TCFenclosingSEHTry(void)
{
    for (tagSEHINFO *p = tlsContext.clauses; p; p = p->next)
        if (p->field_4 == 3 && !(p->field_0->flags & 8))
            return p->field_0;
    return 0;
}
