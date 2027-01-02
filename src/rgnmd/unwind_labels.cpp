// build: ltcg
#include "symbol.h"
#include "regions.h"

// The linked searches preserve ecx and edx.
__declspec(noinline) Tuple *Tuple::FindNextLoweredInstr(Tuple *t)
{
    for (Tuple *p = t->next; p; p = p->next)
        if ((p->flags & 1) && (unsigned)p->opcode < 0x4f5 && (unsigned)p->opcode > 0)
            return p;
    return 0;
}

__declspec(noinline) Tuple *Tuple::FindPrevLoweredInstr(Tuple *t)
{
    for (Tuple *p = t->prev; p; p = p->prev)
        if ((p->flags & 1) && (unsigned)p->opcode < 0x4f5 && (unsigned)p->opcode > 0)
            return p;
    return 0;
}

enum RegionTransitionType { closing = 1 };

// @ 0x101b2d20 forced 0,1,3,4,6,8,9,21,2,5,7,10/11,12,13,14,15,16,17,18,19,20
void RgnMdPadEhCommon(Tuple *t, tagREGION *region, RegionTransitionType transition)
{
    Tuple *prev = Tuple::FindPrevLoweredInstr(t);
    if (!prev)
        return;
    Tuple *next;
    if (!((unsigned)t->opcode < 0x4f5 && (unsigned)t->opcode > 0) && t->kind != 0x18)
        next = Tuple::FindNextLoweredInstr(t);
    else
        next = t;
    if (prev->opcode == 0x18)
        prev = RgnMdInsertNopAfter(prev, prev->field_2c, prev->region);
    if (transition == closing && region->kind == 3 && !region->handlerKind && region->parent != next->region) {
        Tuple *p = t->prev;
        while (p != prev && (!(p->flags & 1) || p->region != region))
            p = p->prev;
        if (p && (p->flags & 1))
            prev = p;
        RgnMdInsertNopAfter(prev, next->field_2c, region->parent);
    }
}

// @ 0x10119020 forced 0,1,8,9,2/3,4,5,6,7; shrinkwrap off; prio end first; reg end ebx; reg t esi; reg next edi; reg t249 ecx; reg t241 eax; speed off
void RgnMdFixUnwindLabels(tagFUNC *func)
{
    Tuple *end = func->graph->last->last;
    Tuple *next;
    for (Tuple *t = func->graph->first->marker->next; t != end; t = next) {
        next = t->next;
        if (t->kind != 0x1a)
            continue;
        unsigned unwind = (((tagSYMBOL *)t->field_2c)->labelFlags >> 3) & 1;
        if (!unwind)
            continue;
        Tuple *after = Tuple::FindNextLoweredInstr(t);
        __assume(after != 0);
        if (t->region != after->region)
            RgnMdInsertNopAfter(t, after->field_2c, t->region);
        Tuple *before = Tuple::FindPrevLoweredInstr(t);
        if (before && t->region != before->region)
            RgnMdInsertNopAfter(t->prev, after->field_2c, t->region);
    }
}

extern TupleType g_103fa848;
tagSYMBOL *newname(unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long);
void ItfAddPasForTmpVar(tagSYM *);

// @ 0x10103370 exact
void RgnMdInitializeUWHelper(tagFUNC *func)
{
    Tuple *where = Tuple::FindNextOpcode(func->graph->first->marker, 0x595);
    tagSYMBOL *helper = newname(1, 8, 1, functionPool, 4, 0);
    helper->flags_42 |= 0x80;
    func->region->helper = helper;
    Tuple::InsertBefore(where, Tuple::MakePragma(0x596));
    Tuple *var = Tuple::MakeUserVar(func->region->helper);
    Tuple::MakeUnary(0x13b, g_103fa848, var, Tuple::MakeIntConst(g_103fa848, -2), Tuple::InsertBefore, where);
    var->operandFlags |= 0x2000;
    var->sym->flags |= 2;
    var->sym->flags_a |= 4;
    var->sym->flags_a |= 1;
    ItfAddPasForTmpVar(var->sym);
}
