// build: ltcg
// Undoes common subexpressions, a computation again at each of its uses, where too much would be live otherwise.
#include "fleet/mdmiscw_wvm.h"
#include "accessors.h"
#include "context.h"
CHECKED_READ(line)

void WvmUndoAttemptUndo(tagSYM *sym, Tuple *t, tagWVMUNDOINFO *undo, int recalc);

// The body of src/mdmiscw/lifetimes.cpp: the walk below relies on this callee leaving edx alone.
__declspec(noinline) tagWVMUNDOINFO *WvmUndoGetUndoInfo(tagSYM *sym, Tuple *t)
{
    if (t->kind != KIND_ENTRY)
        sym = t->dst->sym;
    for (tagWVMUNDOINFO *undo = (tagWVMUNDOINFO *)sym->field_38_p; undo; undo = undo->next)
        if (undo->def == t)
            return undo;
    return 0;
}

// @ 0x101f9470 exact
void WvmUndoRecalcs(tagFUNC *func)
{
    Tuple *next;
    for (Tuple *t = func->graph->firstBlock->first; t; t = next) {
        next = t->next;
        if (!(t->flags & TUPLE_IS_INSTR) || t->opcode == OP_PHI)
            continue;
        Tuple *dst = t->dst;
        if (!dst || !(dst->field_14 & ~3) || dst->kind != KIND_SYM)
            continue;
        if (!((1 << dst->type.BaseType()) & 0x1e) || ((unsigned short)dst->type.bits & 0xfff) != 4)
            continue;
        tagSYM *sym = dst->sym;
        if (sym->kind != 3 || sym->field_18 || sym->owner_sym->field_10)
            continue;
        tagWVMUNDOINFO *undo = WvmUndoGetUndoInfo(sym, t);
        if (undo->uses < 2 || (undo->flags & UNDO_NO))
            continue;
        LivePoint *end = undo->end->next;
        LivePoint *point;
        for (point = undo->begin; point != end; point = point->next)
            if (point->live > 6 || ((point->flags & 1) && point->live > 4))
                break;
        if (point == end)
            continue;
        unsigned *p = &((unsigned &)tlsContext.line); // The original finds the variable before it reads the line.
        *p = Read_line(t);
        unsigned short line = Read_line(t);
        if (line)
            ((unsigned &)tlsContext.sourceLine) = line + func->firstLine;
        WvmUndoAttemptUndo(sym, t, undo, 1);
    }
}

// @ 0x101f88c0 forced reg prev ebx
void WvmUndoAddrCSEs(tagFUNC *func)
{
    Tuple *prev;
    for (Tuple *t = func->graph->lastBlock->last; t; t = prev) {
        prev = t->prev;
        if (!(t->flags & TUPLE_IS_INSTR) || t->opcode == OP_PHI)
            continue;
        Tuple *dst = t->dst;
        if (!dst || dst->kind != KIND_SYM || !((1 << dst->type.BaseType()) & 0x1e))
            continue;
        tagSYM *sym = dst->sym;
        if (sym->kind != 3 && sym->kind != 4 && sym->kind != 5 && sym->kind != 6)
            continue;
        if ((sym->flags & 2) || sym->owner_sym->field_10)
            continue;
        tagWVMUNDOINFO *undo = WvmUndoGetUndoInfo(sym, t);
        if (undo->uses < 2 || undo->valueUses || (undo->flags & UNDO_NO))
            continue;
        unsigned *p = &((unsigned &)tlsContext.line); __assume(p != 0); // The original finds the variable before it reads the line.
        *p = t->line;
        unsigned short line = Read_line(t);
        if (line)
            ((unsigned &)tlsContext.sourceLine) = line + func->firstLine;
        WvmUndoAttemptUndo(sym, t, undo, 0);
    }
}
