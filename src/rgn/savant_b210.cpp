// build: ltcg
// RgnRemoveOpleave (rgn.obj): turns the leave tuples (0x54f) of a function into branches, or removes them.
#include <string.h>
#include "accessors.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagSYM;
struct tagFUNC;

struct tagREGION {
    int id;                                             // 0x00
    int kind;                                           // 0x04
};

struct BottomUpInformation {
    bool get_ipIsNoReturn();
};

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    unsigned opcode;                                    // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d
    unsigned char field_e;                              // 0x0e
    unsigned char condition;                            // 0x0f
    int type;                                           // 0x10
    int field_14;                                       // 0x14
    int field_18;                                       // 0x18
    tagREGION *region;                                  // 0x1c
    int field_20;                                       // 0x20
    union {
        unsigned char section;                          // 0x24: how many 0x59f tuples come before this one
        tagSYM *sym;                                    // 0x24: of a leaf
    };
    int field_28;                                       // 0x28
    struct LabelInfo *labelInfo;                        // 0x2c: of a label
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34
    int field_38;                                       // 0x38
    void *field_3c;                                     // 0x3c

    static int HasBranchLabel(Tuple *t);
    static Tuple *FindPrevInstrEBB(Tuple *t);
    static Tuple *FindNextInstr(Tuple *t);
    static void RemoveBranch(Tuple *t);
    static void RemoveLabel(Tuple *t);
    static int HasFallThrough(Tuple *t);
    static Tuple *FindNextLabelOrInstr(Tuple *t);
    static void InvertCBranch(Tuple *t);
    static void ReplaceBranchTarget(Tuple *t, Tuple *dest, int flag);
};

unsigned long MapOpcode(unsigned long op);
extern const char g_100193d8[];

struct CallGraphNode {
    char field_0[0x50];
    BottomUpInformation bottomUp;                       // 0x50
};

#pragma pack(push, 1)
struct tagSYM {
    int field_0;                                        // 0x00
    char *name;                                         // 0x04
    char field_8[0x18];                                 // 0x08
    unsigned char field_20;                             // 0x20
    char field_21[0x13];
    unsigned char storage;                              // 0x34
    char field_35[2];
    Tuple *label;                                       // 0x37
    unsigned field_3b_low : 15;                         // 0x3b
    unsigned bit_15 : 1;
    unsigned field_3b_high : 16;
    char field_3f[0x19];                                // 0x3f
    CallGraphNode *node;                                // 0x58
};

struct LabelInfo {
    char field_0[0x3f];
    int references;                                     // 0x3f
    char field_43[4];
    unsigned char field_47;                             // 0x47
};
#pragma pack(pop)

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                                       // 0x1c
    Tuple *last;                                        // 0x20
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                                    // 0x00
    tagBLOCK *last;                                     // 0x04
};

struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;                                // 0x08
    char field_c[0x20];
    tagREGION *root;                                    // 0x2c
};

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
    CallGraphNode *node = s->node;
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
    return s->storage == 4;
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
        if (callee->field_20 & 0x80)
            return true;
        if (IsFunction(callee) && IsNoReturnCandidate(callee)
            && GetBottomUp(Read_sym(prev->src))->get_ipIsNoReturn())
            return true;
        if (!memcmp(prev->src->sym->name, g_100193d8, 14))
            return true;
    }
    return false;
}

// Returns the tuple to go on with. `home` holds the next one: the original reads it again on every way out.
static __forceinline Tuple *SimplifyOpleave(tagFUNC *func, Tuple *t, Tuple *next, Tuple *volatile &home)
{
    if (Tuple::HasBranchLabel(t)) {
        Tuple *prev = Tuple::FindPrevInstrEBB(t);
        while (prev && prev->opcode == 0x54d)
            prev = Tuple::FindPrevInstrEBB(prev);
        if (IsRedundant(func, t, prev)) {
            Tuple *label = t->src->sym->label;
            Tuple::RemoveBranch(t);
            if (label->labelInfo->references == 0 && !(label->labelInfo->field_47 & 1)) {
                next = next == label ? label->next : home;
                Tuple::RemoveLabel(label);
                return next;
            }
            return home;
        }
        if (prev && prev->kind == 0x11 && (prev->field_3c || IsBranchOpcode(prev->opcode))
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
    t->opcode = MapOpcode(0x103);
    t->flags &= ~8;
    return home;
}

// @ 0x10118dd0 forced 0,5,1,4,2,3,6,7,8,58,59,9,10,13,11,12,14,15,16,17,18,49,50,51,52,54,57,19,20,21,22,30,46,55,56,23,24,25,26,27,28,29~,31,39,40,41,42,43,44,48,45,53/32,33,34,35,36,37,38,47; counts entry=1000 bi@1.0=0:0:0; frame align pad; shrinkwrap off; speed off; reg func#1 ebx; reg sections ecx; reg t#2 edx; corder end < home; reg t781 eax; reg t782 cl
void RgnRemoveOpleave(tagFUNC *func, int)
{
    int sections = 0;
    for (Tuple *t = func->graph->first->first; t; t = t->next) {
        if (t->kind == 0x16 && t->opcode == 0x59f)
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
        if (t->opcode == 0x54f)
            next = SimplifyOpleave(func, t, next, home);
    }
}
