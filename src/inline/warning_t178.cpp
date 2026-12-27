// Creating an inlining warning and linking it into the thread-local warning list.
#include "fleet/tuple_s012.h"
#include "context.h"

struct tagSYMBOL;

struct tagINL_WARNING {
    tagINL_WARNING *next;          // +0
    unsigned int arg1;             // +4
    int arg2;                      // +8
    tagSYMBOL *sym;                // +0xc
    int field_10;
    int field_14;
    void *field_18;
    int field_1c;
};

extern tagINL_WARNING *__fastcall InlAllocWarning();

// @ 0x101963d0 exact
void __fastcall InlCreateWarning(unsigned int a, int b, tagSYMBOL *sym)
{
    tagINL_WARNING *w = InlAllocWarning();
    w->arg1 = a;
    w->arg2 = b;
    w->sym = sym;
    w->field_10 = tlsContext.tls_dcb8;
    w->field_14 = tlsContext.sourceLine;
    w->field_18 = ((void *&)tlsContext.module);
    w->field_1c = ((int &)tlsContext.moduleName);
    w->next = 0;
    *(tagINL_WARNING **)((tagINL_WARNING *&)tlsContext.warningTail) = w;
    ((tagINL_WARNING *&)tlsContext.warningTail) = w;
}
