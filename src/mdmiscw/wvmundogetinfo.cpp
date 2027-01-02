// Collects the definitions and uses of the pointer temporaries, and how many of them are live.
#include "fleet/mdmiscw_wvm.h"

tagWVMUNDOINFO *WvmUndoGetUndoInfo(tagSYM *sym, Tuple *t);
int WvmUndoUsedInAddr(Tuple *t, Tuple *leaf, tagWVMUNDOINFO *undo);

#include "accessors.h"
CHECKED_READ(sym)

static __forceinline int IsPrivate(tagSYM *sym)
{
    return (sym->kind == 3 || sym->kind == 4 || sym->kind == 5 || sym->kind == 6) && !(sym->flags & 2);
}
static __forceinline int IsCounted(tagSYM *sym)
{
    return ((1 << sym->type.BaseType()) & 0x1e) && !(tagSYM *)sym->owner_sym->field_10;
}

// @ 0x101f90c0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,26,25,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90; reg _block$2 eax
void WvmUndoGetInfo(tagFUNC *func)
{
    tagBLOCK *block = 0;
    unsigned position = 0;
    for (Tuple *t = func->graph->firstBlock->first; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR)) {
            if (t->kind == KIND_BLOCK) {
                if (t->bb)
                    block = t->bb;
                continue;
            }
            if (t->kind != KIND_ENTRY)
                continue;
            for (Tuple *p = t->parameters; p; p = p->next) {
                if (p->sym->flags & 2)
                    continue;
                for (tagSYM *sym = p->sym->owner_sym; sym; sym = sym->next) {
                    tagWVMUNDOINFO *undo = (tagWVMUNDOINFO *)getmem(8, sizeof(tagWVMUNDOINFO));
                    undo->def = t;
                    undo->block = block;
                    undo->lastUseBlock = block;
                    undo->position = position;
                    undo->lastUse = position;
                    sym->field_38_p = undo;
                }
            }
            position++;                              // in each branch, here and below: one after them moves registers
        } else {
            if (t->opcode == OP_PHI && !PhiLiveOf(t))
                continue;
            Tuple *dst = t->dst;
            tagSYM *sym;                             // assigned in the test: with a second read dst gets ecx, not edi
            if (dst && KindOf(dst) == KIND_SYM && IsPrivate(sym = dst->sym)) {
                tagWVMUNDOINFO *undo = (tagWVMUNDOINFO *)getmem(8, sizeof(tagWVMUNDOINFO));
                undo->def = t;
                undo->block = block;
                undo->lastUseBlock = block;
                undo->position = position;
                undo->lastUse = position;
                tagWVMUNDOINFO *last = (tagWVMUNDOINFO *)sym->field_38_p;
                if (!last)
                    sym->field_38_p = undo;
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
            position++;
        }
    }

    int live = 0;
    LivePoint *points = 0;
    position--;
    block = func->graph->lastBlock;
    for (Tuple *t = block->last; t; t = t->prev) {
        unsigned char kind = KindOf(t);
        if (!(t->flags & TUPLE_IS_INSTR)) {
            if (kind == KIND_BLOCK) {
                if (t->bb)
                    block = t->bb->prev;
                continue;
            }
            if (kind != KIND_ENTRY)
                continue;
            for (Tuple *p = t->parameters; p; p = p->next) {
                tagSYM *sym = p->sym;
                if (!((1 << sym->type.BaseType()) & 0x1e) || (sym->flags & 2) || (tagSYM *)sym->owner_sym->field_10)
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
            position--;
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
                    undo->lastUseBlock = block;
                    undo->lastUse = position;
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
            position--;
        }
    }
}
