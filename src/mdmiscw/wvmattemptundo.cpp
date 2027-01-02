// build: ltcg
// Undoes one common subexpression: the computation is repeated at each use, if that keeps no more values live.
#include "fleet/mdmiscw_wvm.h"
#include "accessors.h"
#include "context.h"

CHECKED_READ(kind)
CHECKED_READ(sym)

tagWVMUNDOINFO *WvmUndoGetUndoInfo(tagSYM *sym, Tuple *t);

// The body of src/tuple/findsrcsym.cpp: the walk below relies on this callee leaving edx alone.
__declspec(noinline) Tuple *Tuple::FindSrcSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->src; leaf; leaf = leaf->next)
        if ((1 << leaf->kind) & 6) {
            tagSYM *s = leaf->sym;
            if (s == sym || (s->owner == sym->owner && (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset)))
                break;
        }
    return leaf;
}

// IsSymOrReg with a read of its own, so that the shift is done again as in the original.
static __forceinline int IsSymOrRegAgain(Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 6;
    if (!mask)
        return 0;
    return mask;
}

// The first operand that may have another value at the uses.
static __forceinline Tuple *FindVaryingOperand(Tuple *leaf)
{
    for (; leaf; leaf = leaf->next) {
        if (IsSymOrReg(leaf)) {
            if (IsSymOrRegAgain(leaf) && Read_sym(leaf)->field_18)
                return leaf;
            if (Read_sym(leaf)->flags & 2)
                return leaf;
            if (Read_sym(leaf)->kind != 3 && Read_sym(leaf)->kind != 4 && Read_sym(leaf)->kind != 5
                && Read_sym(leaf)->kind != 6)
                return leaf;
            if (Read_sym(leaf)->owner_sym->type.BaseType() == 6 || Read_sym(leaf)->owner_sym->type.BaseType() == 7)
                return leaf;
        } else if (leaf->kind == 6)
            return leaf;
    }
    return leaf;
}
// @ 0x101f89b0 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1
void WvmUndoAttemptUndo(tagSYM *sym, Tuple *t, tagWVMUNDOINFO *undo, int recalc)
{
    switch (t->opcode) {
    case OP_LEA:
        if (!recalc && (t->src->operandFlags & 0xf) && (undo->flags & UNDO_SCALED))
            return;
        break;
    case OP_ADD:
        break;
    case OP_SUB:
        if (KindOf(t->src->next) == KIND_INTCONST)
            break;
        return;
    default:
        return;
    }

    if (FindVaryingOperand(t->src))
        return;

    tagSYM *sources = 0;
    tagWVMUNDOINFO *undos = 0;
    for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
        if (leaf->kind != KIND_SYM)
            continue;
        tagSYM *s = leaf->sym;
        if (s->owner_sym->field_10)
            continue;
        tagSYM *seen;
        for (seen = sources; seen; seen = seen->next_34)
            if (seen == s)
                break;
        if (seen)
            continue;
        s->next_34 = sources;
        sources = s;
        Tuple *def = leaf->ud_link;
        if (!def)
            return;
        tagWVMUNDOINFO *u = WvmUndoGetUndoInfo(s, def->ud_link);
        u->nextSource = undos;
        undos = u;
    }
    if (!sources)
        return;
    if (sources->next_34) {
        tagWVMUNDOINFO *u;
        for (u = undos; u; u = u->nextSource) {
            if (u->lastUse >= undo->lastUse || u->lastUseBlock == undo->lastUseBlock)
                break;
            if (u->next && u->next->block == undo->lastUseBlock)
                break;
        }
        if (!u && recalc)
            return;
        if (!recalc && (undo->flags & UNDO_IN_LEA))
            return;
    }
    tagWVMUNDOINFO *u = undos;
    for (; sources; sources = sources->next_34, u = u->nextSource)
        if (u->next && u->next->position < undo->lastUse)
            break;
    if (sources)
        return;

    // The operands now live as long as the value did.
    LivePoint *end = undo->end->next;
    for (; undos; undos = undos->nextSource) {
        undos->uses += undo->uses;
        if (!recalc)
            undos->valueUses--;
        if (undo->lastUse > undos->lastUse) {
            undos->lastUse = undo->lastUse;
            undos->lastUseBlock = undo->lastUseBlock;
            for (LivePoint *p = undos->end->next; p != end; p = p->next)
                p->live++;
            undos->end = undo->end;
        }
    }
    for (LivePoint *p = undo->begin; p != end; p = p->next)
        p->live--;

    CContext *state = &tlsContext;
    __assume(state != 0); // Keeps the address of the state apart from its use, as in the original.
    state->line = 0;
    unsigned uses = undo->uses;
    for (Tuple *use = t->next; use; use = use->next) {
        if (!(use->flags & TUPLE_IS_INSTR) || use->opcode == OP_PHI)
            continue;
        for (Tuple *src = Tuple::FindSrcSym(use, sym); src; src = Tuple::FindSrcSym(use, sym)) {
            if (!src->ud_link || src->ud_link->ud_link != t)
                break;
            uses--;
            Tuple *copy = Tuple::Copy(t, MEMPOOL_DEFAULT);
            copy->line = 0;
            Tuple::InsertBefore(use, copy);
            Tuple *value = Tuple::MakeTmpReg(copy->type);
            Tuple::ReplaceDst(copy, copy->dst, value);
            value->sym->def = copy;
            Tuple::ReplaceSrc(use, src, value);
        }
        if (!uses)
            break;
    }
    Tuple::Remove(t, 0);
}
