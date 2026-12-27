// build: ltcg
#include "try_states.h"
#include "context.h"
tagSYMBOL *newlabel();

// @ 0x101b16b0 forced 0,1,2,3,4,5,6,7,9,10,12,13,14,15,16,8,11; reg sym eax; speed off
void RgnCleanupNewStatesHelper(Tuple *t, tagREGION *region, tagREGION *old)
{
    for (; t && t->region != region; t = t->next) {
        t->set_region(region);
        if (t->kind == 0x11 && Tuple::HasBranchLabel(t) && t->opcode != 0x54d) {
            tagSYMBOL *sym = (tagSYMBOL *)t->src->field_24;
            Tuple *target = Tuple::FindNextInstr(sym->label);
            if (target && target->opcode == 0x57f)
                target = Tuple::FindNextInstr(target);
            if (target && old == target->region)
                RgnCleanupNewStatesHelper(target, region, old);
        }
        if ((t->flags & TUPLE_IS_INSTR) && !Tuple::HasFallThrough(t))
            break;
    }
}

// @ 0x101055f0 forced 0,1,16,2,3,4,5,9,10,11,14,15,12,13~/6,7,8; cse L9#5 off; speed off
void RgnCleanupNewStates(tagFUNC *func, Tuple *t)
{
    tagREGION *old = t->region;
    int state = infoOf(t)->state;
    tagREGION *r = Tuple::GetRegion(t);
    if (!r || r == func->root)
        return;
    int last = infoOf(r->start)->tryInfo->lastState;
    __assume(r->start != 0);
    if (infoOf(r->start)->tryInfo->firstState <= state && last >= state)
        return;
    TryInfo *info;
    do {
        if (r->kind == 3 || r->kind == 2 || r->kind == 7)
            r = r->parent;
        else
            r = r->parent->parent;
        if (!r || r == func->root)
            break;
        info = infoOf(r->start)->tryInfo;
    } while (info->firstState > state || info->lastState < state);
    Tuple *label = Tuple::MakeLabel(newlabel());
    Tuple *branch = Tuple::MakeBranch(0x54f, 0, label, 0, 0, Tuple::InsertBefore, t);
    branch->set_region(Tuple::GetRegion(t));
    Tuple::InsertBefore(t, label);
    if (r != func->root)
        RgnCleanupNewStatesHelper(t, r, old);
}

char *getmem(unsigned, unsigned);

// @ 0x101a3690 forced 0,1,2,3,4,8,5,7,9,6; shrinkwrap off; reg t253 eax; speed off
void RgnTranslateTry(tagREGION *region)
{
    if (region->tryKind != 2)
        return;
    int count = 0;
    TryInfo *info = infoOf(region->start)->tryInfo;
    region->flags &= ~4;
    for (CatchEntry *c = info->catches; c; c = c->next)
        ++count;
    region->catches = (tagREGION **)getmem(0, count * sizeof(tagREGION *));
    region->count = count;
    region->firstState = info->firstState;
    region->field_3c = info->field_14;
    region->lastState = info->lastState;
    int i = 0;
    for (CatchEntry *c = info->catches; c; c = c->next, ++i) {
        Tuple *t = Tuple::FindNextInstr(c->symbol->label);
        if (t->opcode == 0x581)
            t = t->next;
        tagREGION *handler = Tuple::GetRegion(t);
        region->catches[i] = handler;
        handler->catchIndex = i;
    }
}

// As in setregionblock_ltcg.cpp, set_region leaves the tuple in ecx.
__declspec(noinline) void Tuple::set_region(tagREGION *r)
{
    region = tlsContext.managed ? 0 : r;
}
