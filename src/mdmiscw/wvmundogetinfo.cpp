// Collects the definitions and uses of the pointer temporaries, and how many of them are live.
#include "fleet/mdmiscw_wvm.h"

tagWVMUNDOINFO *WvmUndoGetUndoInfo(tagSYM *sym, Tuple *t);
int WvmUndoUsedInAddr(Tuple *t, Tuple *leaf, tagWVMUNDOINFO *undo);

#include "accessors.h"
CHECKED_READ(sym)

static __forceinline int IsPrivate(tagSYM *sym)
{
    return (sym->kind == 3 || sym->kind == 4 || sym->kind == 5 || sym->kind == 6) && !(sym->field_9 & 2);
}
static __forceinline int IsCounted(tagSYM *sym)
{
    return ((1 << sym->type.BaseType()) & 0x1e) && !sym->owner->field_10;
}

// @ 0x101f90c0 open 99% regalloc: with `prio _block$1 last; reg _func$1 ecx; reg _block$2 eax; reg _block$2#3 ecx; prio s1160 last; reg _live$1#7 edx; reg _dst$1#1 edi; prio _undo$1#5 last` and the block order 0..24,26,25,27..62,64..85,63,86..90 one instruction is left: at the end of the second loop the original reloads points after t = t->prev, ours before position--. About 1,900 further single lines (prio, reg, spill and recalc of every value, every flow site off, counts, shrinkwrap, padding) and 11 spellings of the loop's step do not move it
void WvmUndoGetInfo(tagFUNC *func)
{
    tagBLOCK *block = 0;
    unsigned position = 0;
    for (Tuple *t = func->graph->firstBlock->first; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR)) {
            if (t->kind == KIND_BLOCK) {
                if (t->block)
                    block = t->block;
                continue;
            }
            if (t->kind != KIND_ENTRY)
                continue;
            for (Tuple *p = t->parameters; p; p = p->next) {
                if (p->sym->field_9 & 2)
                    continue;
                for (tagSYM *sym = p->sym->owner; sym; sym = sym->field_10) {
                    tagWVMUNDOINFO *undo = (tagWVMUNDOINFO *)getmem(8, sizeof(tagWVMUNDOINFO));
                    undo->def = t;
                    undo->block = block;
                    undo->lastUseBlock = block;
                    undo->position = position;
                    undo->lastUse = position;
                    sym->undoInfo = undo;
                }
            }
        } else {
            if (t->opcode == OP_PHI && !PhiLiveOf(t))
                continue;
            Tuple *dst = t->dst;
            if (dst && KindOf(dst) == KIND_SYM && IsPrivate(dst->sym)) {
                tagSYM *sym = dst->sym;
                tagWVMUNDOINFO *undo = (tagWVMUNDOINFO *)getmem(8, sizeof(tagWVMUNDOINFO));
                undo->def = t;
                undo->block = block;
                undo->lastUseBlock = block;
                undo->position = position;
                undo->lastUse = position;
                tagWVMUNDOINFO *last = sym->undoInfo;
                if (!last)
                    sym->undoInfo = undo;
                else {
                    tagWVMUNDOINFO *next;
                    do {
                        next = last->next;
                        if (next)
                            last = next;
                    } while (next);
                    last->next = undo;
                }
            }
        }
        position++;
    }

    int live = 0;
    LivePoint *points = 0;
    position--;
    block = func->graph->lastBlock;
    for (Tuple *t = block->last; t; t = t->prev) {
        unsigned char kind = KindOf(t);
        if (!(t->flags & TUPLE_IS_INSTR)) {
            if (kind == KIND_BLOCK) {
                if (t->block)
                    block = t->block->prev;
                continue;
            }
            if (kind != KIND_ENTRY)
                continue;
            for (Tuple *p = t->parameters; p; p = p->next) {
                tagSYM *sym = p->sym;
                if (!((1 << sym->type.BaseType()) & 0x1e) || (sym->field_9 & 2) || sym->owner->field_10)
                    continue;
                tagWVMUNDOINFO *undo = WvmUndoGetUndoInfo(Read_sym(p), t);
                if (undo->uses > 0) {
                    live--;
                    LivePoint *point = (LivePoint *)getmem(8, sizeof(LivePoint));
                    point->next = points;
                    point->live = live;
                    points = point;
                    undo->begin = point;
                }
            }
        } else {
            if (kind == KIND_CALL && points)
                points->flags |= 1;
            if (t->opcode == OP_PHI && !PhiLiveOf(t))
                continue;
            Tuple *dst = t->dst;
            if (dst && KindOf(dst) == KIND_SYM && IsPrivate(dst->sym) && IsCounted(dst->sym)) {
                tagWVMUNDOINFO *undo = WvmUndoGetUndoInfo(dst->sym, t);
                if (undo->uses > 0) {
                    live--;
                    LivePoint *point = (LivePoint *)getmem(8, sizeof(LivePoint));
                    point->next = points;
                    point->live = live;
                    points = point;
                    undo->begin = point;
                }
            }
            for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
                if (KindOf(leaf) != KIND_SYM || !IsPrivate(leaf->sym))
                    continue;
                tagSYM *sym = leaf->sym;
                if (!leaf->ud_link)
                    continue;
                Tuple *def = leaf->ud_link->ud_link;
                if (def->opcode == OP_PHI && !PhiLiveOf(def))
                    continue;
                tagWVMUNDOINFO *undo = WvmUndoGetUndoInfo(sym, def);
                if (t->opcode == OP_PHI)
                    undo->flags |= UNDO_NO;
                if (position <= undo->position) {
                    undo->flags |= UNDO_NO;
                    continue;
                }
                if (undo->uses == 0) {
                    undo->lastUse = position;
                    undo->lastUseBlock = block;
                    if (IsCounted(sym)) {
                        live++;
                        LivePoint *point = (LivePoint *)getmem(8, sizeof(LivePoint));
                        point->next = points;
                        point->live = live;
                        points = point;
                        undo->end = point;
                    }
                }
                undo->uses++;
                if ((leaf->operandFlags & 0x80) && t->opcode != OP_LEA)
                    continue;
                if (!WvmUndoUsedInAddr(t, leaf, undo))
                    undo->valueUses++;
            }
        }
        position--;
    }
}
