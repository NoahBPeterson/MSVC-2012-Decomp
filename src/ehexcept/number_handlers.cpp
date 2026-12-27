// build: ltcg
#include "catch_records.h"
#include "context.h"
struct tagSYM {
    char field_0[9];
    unsigned char flags, flags_a;
    tagSYM *root, *next;
};
struct tagFUNC {
    char field_0[0x48];
    unsigned lineBase;
    char field_4c[0x9c];
    unsigned flags;
};
tagSYM *SymMakeUserVar(tagSYMBOL *);
int EhGenFunclet(Tuple *);
Tuple *EhgUpdateEhState(int, int, _eh_info *, Tuple *);

// The linked callers keep EDX across these two calls.
__declspec(noinline) void SymSetAddrTaken(tagSYM *sym)
{
    if (!(sym->flags & 2))
        for (tagSYM *p = sym->root; p; p = p->next)
            p->flags |= 2;
}

__declspec(noinline) Tuple *Tuple::FindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if (t->flags & TUPLE_IS_INSTR)
            return t;
    return 0;
}

// @ 0x10193020 forced 0,1,2,7,9,3,5,6,8,4; shrinkwrap off; speed off
void NumOPCATCH(Tuple *t)
{
    if (exceptData(t)->handler == exceptData(t)->tryInfo->first) {
        ehstate_pop();
        exceptData(t)->tryInfo->catchState = tlsContext.nextState - 1;
        ehstate_push(new_ehinfo(6, 0, 0));
    }
    exceptData(t)->info = tlsContext.ehState;
    tagSYMBOL *variable = exceptData(t)->handler->variable;
    if (variable) {
        tagSYM *sym = SymMakeUserVar(variable);
        if (sym->root->next)
            SymSetAddrTaken(sym);
        else
            sym->flags |= 2;
        sym->flags_a |= 4;
    }
    if (exceptData(t)->handler->funclet)
        EhGenFunclet(t);
}

// @ 0x101a4840 forced 0,2,3,4,5,6,1; reg t210 edx; reg t213 ecx
void NumOPEHENDTRY(Tuple *t, tagFUNC *func)
{
    _eh_try_info *owner = exceptData(t)->tryInfo;
    _eh_info *info = owner->info;
    ehstate_pop();
    if (func->flags & 2) {
        exceptData(t)->tryInfo->endState = tlsContext.nextState - (owner->finallyInfo != 0) - 1;
    } else {
        exceptData(t)->tryInfo->endState = tlsContext.nextState - 1;
        Tuple *next = Tuple::FindNextInstr(t);
        if (next) {
            // volatile: the original reads the line again after it has stored the current one.
            *(volatile unsigned *)&((unsigned &)tlsContext.line) = ((volatile Tuple *)next)->line;
            if (next->line)
                ((unsigned &)tlsContext.sourceLine) = func->lineBase + next->line;
        }
        EhgUpdateEhState(info->previousState, -2, 0, t);
    }
}
