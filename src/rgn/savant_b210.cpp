// build: ltcg
// RgnRemoveOpleave (rgn.obj): turns the leave tuples (0x54f) of a function into branches, or removes them.
#include "bottomup.h"
#include "func.h"
#include "block.h"
#include <string.h>
#include "accessors.h"
#include "tuple.h"
#include "symbol.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagREGION {
    int id;                                             // 0x00
    int kind;                                           // 0x04
};


unsigned long MapOpcode(unsigned long op);

struct CallGraphNode {
    char field_0[0x50];
    BottomUpInformation bottomUp;                       // 0x50
};

#pragma pack(push, 1)
struct LabelInfo {
    char field_0[0x3f];
    int references;                                     // 0x3f
    char field_43[4];
    unsigned char field_47;                             // 0x47
};
#pragma pack(pop)

// Has its body here because RgnRemoveOpleave relies on it leaving edx alone.
__declspec(noinline) Tuple *Tuple::FindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if (t->flags & 1)
            return t;
    return 0;
}

CHECKED_READ(sym)
CHECKED_READ(label)
CHECKED_READ(section)

static __forceinline bool IsBranchOpcode(unsigned op)
{
    if (op == 0x54d)
        return true;
    if (op <= 0x5bb)
        return false;
    if (op >= 0x71d)
        return false;
    if (op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af)
        return false;
    return true;
}

static __forceinline unsigned IsNoReturnCandidate(tagSYM *s)
{
    unsigned bit = s->bit_15;
    __assume(s != 0);
    return bit;
}

static __forceinline BottomUpInformation *GetBottomUp(tagSYM *s)
{
    CallGraphNode *node = (CallGraphNode *)s->field_58;
    __assume(node != 0);
    return &node->bottomUp;
}

static __forceinline unsigned char ConditionOf(Tuple *t)
{
    __assume(t != 0);
    return t->condition & 0x1f;
}

static __forceinline bool IsFunction(tagSYM *s)
{
    __assume(s != 0);
    return s->storage_34 == 4;
}

// Whether nothing flows out of the leave: it goes to the next instruction, or control never reaches it.
static __forceinline bool IsRedundant(tagFUNC *func, Tuple *t, Tuple *prev)
{
    Tuple *after = Tuple::FindNextInstr(t);
    if (func->root->kind == 6 || t->region->kind == 5)
        return true;
    if (after == Tuple::FindNextInstr(t->src->sym->label) && (!after || after->section == t->section))
        return true;
    if (!prev)
        return false;
    if ((prev->flags & 1) && !Tuple::HasFallThrough(prev))
        return true;
    if (prev->kind == 0xe && prev->src->kind == 4 && IsFunction(prev->src->sym)) {
        tagSYM *callee = prev->src->sym;
        if (callee->flags_20_b & 0x80)
            return true;
        if (IsFunction(callee) && IsNoReturnCandidate(callee)
            && GetBottomUp(Read_sym(prev->src))->get_ipIsNoReturn())
            return true;
        if (!memcmp(prev->src->sym->name_4, "_local_unwind", 14))
            return true;
    }
    return false;
}

// Returns the tuple to go on with. `home` holds the next one: the original reads it again on every way out.
static __forceinline Tuple *SimplifyOpleave(tagFUNC *func, Tuple *t, Tuple *next, Tuple *volatile &home)
{
    if (Tuple::HasBranchLabel(t)) {
        Tuple *prev = Tuple::FindPrevInstrEBB(t);
        while (prev && prev->opcode_u32 == 0x54d)
            prev = Tuple::FindPrevInstrEBB(prev);
        if (IsRedundant(func, t, prev)) {
            Tuple *label = t->src->sym->label;
            Tuple::RemoveBranch(t);
            if (((LabelInfo *)label->field_2c)->references == 0 && !(((LabelInfo *)label->field_2c)->field_47 & 1)) {
                next = next == label ? label->next : home;
                Tuple::RemoveLabel(label);
                return next;
            }
            return home;
        }
        if (prev && prev->kind == 0x11 && (prev->field_3c || IsBranchOpcode(prev->opcode_u32))
            && Tuple::HasBranchLabel(prev) && ConditionOf(prev) > 0 && ConditionOf(prev) < 0x11) {
            Tuple *target = prev->src;
            Tuple *destination = Tuple::FindNextInstr(Read_label(Read_sym(target)));
            Tuple *after = Tuple::FindNextInstr(t);
            _ReadWriteBarrier();        // reads the label again, as the original does
            if (after == destination && t->section == Read_section(Read_label(Read_sym(target)))) {
                Tuple::InvertCBranch(prev);
                Tuple::ReplaceBranchTarget(prev, t->src->sym->label, 0);
                Tuple::RemoveBranch(t);
                return home;
            }
        }
        Tuple *target = t->src;
        if (Tuple::FindNextLabelOrInstr(t) == Read_label(Read_sym(target))) {
            _ReadWriteBarrier();
            unsigned char there = Read_section(Read_label(Read_sym(target)));
            __assume(t != 0);
            if (t->section == there) {
                Tuple::RemoveBranch(t);
                return home;
            }
        }
    }
    t->opcode_u32 = MapOpcode(0x103);
    t->flags &= ~8;
    return home;
}

// @ 0x10118dd0 forced 0,5,1,4,2,3,6,7,8,58,59,9,10,13,11,12,14,15,16,17,18,49,50,51,52,54,57,19,20,21,22,30,46,55,56,23,24,25,26,27,28,29~,31,39,40,41,42,43,44,48,45,53/32,33,34,35,36,37,38,47; counts entry=1000 bi@1.0=0:0:0; frame align pad; shrinkwrap off; speed off; reg func#1 ebx; reg sections ecx; reg t#2 edx; corder end < home; reg t781 eax; reg t782 cl
void RgnRemoveOpleave(tagFUNC *func, int)
{
    int sections = 0;
    for (Tuple *t = func->graph->first->first; t; t = t->next) {
        if (t->kind == 0x16 && t->opcode_u32 == 0x59f)
            sections++;
        t->section = sections;
    }

    tagFLOWGRAPH *graph = func->graph;
    Tuple *end = graph->last->last;
    Tuple *next;
    Tuple *volatile home;
    for (Tuple *t = graph->first->first->next; t != end; t = next) {
        next = t->next;
        home = next;
        if (t->opcode_u32 == 0x54f)
            next = SimplifyOpleave(func, t, next, home);
    }
}
