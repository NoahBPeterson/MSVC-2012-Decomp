// build: ltcg
// @ 0x10105410 forced 0,11,1,6,77,12,3,5,4,10~,13,44,45,55,56,14,41,57,42,47,58,59,51,52,53,46,54,2,15,36,18,19,37,21,31,33,34,23,24,17,61,20,16,7,8,9,29,25,26,28,30,38/32,35,22,27,39,40,65,66,67,68,76,60,69,70,71,78,79,80,81,48,49,62,63,64,72,73,74,75,82,83,84,50,43; counts entry=1000000 bi@25.0=0:0:0 bi@89.0=0:0:0 fill; speed off; reg sw ecx; prio k0x71d first; reg k0x5bb ecx; reg region edx; reg k0x71d edi
#include "handlers.h"

tagSYMBOL *newlabel();
unsigned long __fastcall MapOpcode(unsigned long);
void RgnAddErrorTargets(Tuple *);
int RgnIs1ContainedBy2(tagREGION *, tagREGION *);

#pragma pack(push, 1)
struct tagSYM {
    char field_0[0x37];
    Tuple *label;
};
#pragma pack(pop)

extern __declspec(thread) int tls_123f4;

// Has its body here because RgnCleanupTransfer relies on it leaving ecx alone.
__declspec(noinline) void Tuple::set_region(tagREGION *r)
{
    region = tls_123f4 ? 0 : r;
}

static __forceinline tagREGION *GetOuterRegion(tagREGION *region)
{
    if (region->kind == 2 || region->kind == 3 || region->kind == 7)
        return region->parent;
    return region->parent->parent;
}

// The same for this one and edx.
__declspec(noinline) int RgnIs1ContainedBy2(tagREGION *inner, tagREGION *outer)
{
    if (!inner || !outer)
        return 0;
    while (inner) {
        if (inner == outer || GetOuterRegion(inner) == outer)
            return 1;
        inner = GetOuterRegion(inner);
    }
    return 0;
}

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// Whether the first instruction after a label, past a 0x57f, stands in a region.
static __forceinline bool IsLabelInRegion(Tuple *label, Tuple *t)
{
    Tuple *target = Tuple::FindNextInstr(label);
    if (!target)
        return false;
    if (target->opcode == 0x57f)
        target = Tuple::FindNextInstr(target);
    _ReadWriteBarrier();                        // tests the target again, as the original does
    return target && RgnIs1ContainedBy2(target->region, t->region);
}

// A leave or a branch: kinds 0x11 and 0x13.
static __forceinline unsigned IsTransferKind(unsigned char kind)
{
    unsigned bit = (1u << kind) & 0xa0000;
    __assume(kind != 0);
    return bit;
}

static __forceinline bool IsBranchOpcode(const unsigned &op)
{
    if (op == 0x54d)
        return true;
    return op > 0x5bb && op < 0x71d && op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af;
}

// Whether the condition field of a branch means something.
static __forceinline bool HasCondition(Tuple *t, const unsigned &op)
{
    return t->kind == 0x11 && (t->field_3c || IsBranchOpcode(op));
}

static __forceinline bool IsUnconditional(Tuple *t, const unsigned &op)
{
    if (t->kind == 0x11 && !(t->field_3c || IsBranchOpcode(op)))
        return true;
    return HasCondition(t, op) && !(t->condition & 0x1f);
}

void __fastcall RgnCleanupTransfer(tagFUNC *f, Tuple *t)
{
    unsigned *op = (unsigned *)&t->opcode;
    if (*op >= 0x548 && (*op <= 0x54f || *op == 0x551))
        return;

    if (*op == 0x550) {                         // OPSWITCH
        if (t->region == f->root)
            return;
        Tuple *sw = t->field_50 & 2 ? (Tuple *)t->field_40 : t;
        while (sw) {
            Tuple *label = sw->kind == 0x13 ? (Tuple *)sw->field_3c : (Tuple *)sw->ud_link;
            if (!IsLabelInRegion(label, t)) {
                Tuple *n = Tuple::MakeLabel(newlabel());
                Tuple *br = Tuple::MakeBranch(0x54f, 0, label, 0, 0, Tuple::InsertAfter, t);
                br->set_region(t->region);
                Tuple::InsertAfter(t, n);
                RgnAddErrorTargets(br);
                Tuple::ReplaceSwitchCaseTarget(sw, n, 1);
            }
            sw = sw->kind == 0x13 ? (Tuple *)t->field_40 : sw->next;
        }
        return;
    }

    if (t->kind == 0x14) {                      // an EH end marker
        Tuple *p = Tuple::FindNextLabelOrInstr(t);
        while (p && p->opcode == 0x54d) {
            t = p;
            p = Tuple::FindNextLabelOrInstr(p);
        }
        if (!IsTransferKind(p->kind)) {
            if (p->kind != 0x1a) {
                t = p->prev;
                p = Tuple::MakeLabel(newlabel());
                Tuple::InsertAfter(t, p);
            }
            Tuple *br = Tuple::MakeBranch(0x54f, 0, p, 0, 0, Tuple::InsertAfter, t);
            br->set_region(t->region);
            return;
        }
        t = p;
        op = (unsigned *)&t->opcode;
        switch (*op) {
        case 0x548: case 0x549: case 0x54a: case 0x54c: case 0x54e: case 0x54f: case 0x551:
            return;
        }
    }

    if (t->region == f->root)
        return;
    tagREGION *region;
    if (Tuple::HasBranchLabel(t)) {
        // IsLabelInRegion, written out for the region it reads
        Tuple *target = Tuple::FindNextInstr(((tagSYM *)t->src->sym)->label);
        if (target) {
            if (target->opcode == 0x57f)
                target = Tuple::FindNextInstr(target);
            region = t->region;
            if (target && RgnIs1ContainedBy2(target->region, region))
                return;
        } else {
            region = t->region;
        }
    } else {
        region = t->region;
    }
    if (IsUnconditional(t, *op)) {
        unsigned long opcode;
        if (region->kind != 8) {
            RgnAddErrorTargets(t);
            opcode = MapOpcode(0x54f);
        } else {
            opcode = MapOpcode(0x548);
        }
        t->flags |= 8;
        *op = opcode;
    } else {
        Tuple *n = Tuple::MakeLabel(newlabel());
        Tuple::InsertAfter(t, n);
        Tuple *br = Tuple::MakeBranch(0x54f, 0, ((tagSYM *)t->src->sym)->label, 0, 0, Tuple::InsertAfter, t);
        br->set_region(t->region);
        RgnAddErrorTargets(br);
        Tuple::InvertCBranch(t);
        Tuple::ReplaceBranchTarget(t, n, 0);
    }
}
