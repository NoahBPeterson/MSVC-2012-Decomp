// Lays out the unsafe locals in guarded slots and gives the bytes they take.
#include "fesymbol.h"
#include "symbol.h"
#include "context.h"
struct tagMOD;
struct initil;
#pragma pack(push, 1)
#pragma pack(pop)
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *sym;
};
struct _tag_NSYMLIST {
    unsigned count;
    tagSYMLIST *head;
    tagSYMLIST *tail;
    unsigned pool;
};
struct tagFUNC { char field_0[0x4c]; int stackAlign; };
#include "accessors.h"
CHECKED_READ(func)
void SetStackAlignment(tagFUNC *);
_tag_NSYMLIST *ReverseList(_tag_NSYMLIST *);
tagSYM *SSGetBESym(tagSYMBOL *);
void ChangeSymbolAlignment(tagSYMBOL *, unsigned);
long allotemp(long, long);
void InsertGuardAfter(tagSYMBOL *, int);
// @ 0x101c8ff0 forced conv ?InsertGuardAfter@@YIXPAUtagSYMBOL@@H@Z dead=1; frame align pad; reg t245 ecx; prio t248 first; reg t244 eax
long TotalBytesForUnsafeLocals(_tag_NSYMLIST *list)
{
    if (!list->count)
        return 0;
    CContext *state = &tlsContext;
    int saved = Read_func(&tlsContext)->stackAlign;
    SetStackAlignment(Read_func(&tlsContext));
    for (tagSYMLIST *l = ReverseList(list)->head; l; l = l->next) {
        tagSYMBOL *sym = l->sym;
        tagSYM *s = SSGetBESym(sym);
        ChangeSymbolAlignment(l->sym, 0x10);
        sym->offset = allotemp(s->base->size, 1 << (sym->field_40 >> 4));
        InsertGuardAfter(sym, 0);
    }
    long total = ((tagSYMLIST *&)state->unsafeLocals[1])->sym->offset - ((tagSYMLIST *&)state->unsafeLocals[2])->sym->offset;
    state->func->stackAlign = saved;
    return total;
}
