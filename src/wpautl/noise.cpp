// build: ltcg /Ob1
#include "symbol.h"
#include "tuple.h"

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first, *end;
};
struct tagGRAPH {
    tagBLOCK *first, *last;
};
struct tagFUNC {
    unsigned field_0;
    tagSYMBOL *symbol;
    tagGRAPH *graph;
};
tagSYM *EntryHasReturnUDT(Tuple *);

// Comparing through references gives the original's `sete` with a zeroed register in front.
static __forceinline bool Same(tagSYM *const &a, tagSYM *const &b) { return a == b; }

// @ 0x10197720 forced 0,1,3,4,2
int WpaSymIsHiddenParam(tagFUNC *func, Tuple *entry, tagSYM *sym)
{
    tagSYMBOL *symbol = sym->info_c->symbol;
    if (symbol && func->symbol == symbol)
        return 1;
    entry = Tuple::FindNext(func->graph->first->first, 0x17);
    return Same(EntryHasReturnUDT(entry), sym->info_c);
}

// As in tuple/list_edits.cpp, LTCG drops the unused removal argument.
void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// @ 0x1018a640 forced 0,1,6,7,2,3,4,5; shrinkwrap off
void WpaRemoveNoiseTuples(tagFUNC *func)
{
    Tuple *next;
    Tuple *end = func->graph->last->end;
    for (Tuple *t = func->graph->first->first->next; t != end; t = next) {
        next = t->next;
        if (!(t->flags & TUPLE_IS_INSTR) && t->kind == 0x16 &&
            (t->opcode == 0x598 || t->opcode == 0x599))
            Tuple::Remove(t, 0);
    }
}
