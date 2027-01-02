// Sends a branch or a switch case that leaves a scope through a new case of the scope's exit switches.
#include "fesymbol.h"
#include "context.h"
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
#pragma pack(push, 1)
#pragma pack(pop)
struct CaseNode { int field_0; CaseNode *next; int field_8[2]; int value; int field_14; Tuple *target; };
extern TupleType g_103fa150;
static __forceinline int Bit(unsigned flags, int at)
{
    int found = flags >> at & 1;
    if (found)
        found = 1;
    return found;
}
Tuple *ExceptPrevInstrOrLab(Tuple *);
tagSYMBOL *newlabel();
unsigned long MapOpcode(unsigned long);
// @ 0x101838b0 forced 0,1,3,5,6,7,8,9,15,17,18~,14,20,21,23,2,4,22,16,10,11,19/12,13
void ExceptInsertScopeExit(Tuple *branch, Tuple *caseTuple, Tuple *exitSwitch, Tuple *outerSwitch)
{
    Tuple *label = ExceptPrevInstrOrLab(ExceptPrevInstrOrLab(exitSwitch));
    if (label->kind != 0x1a || !Bit(label->label->flags_47, 3)) {
        Tuple *made = Tuple::MakeLabel(newlabel());
        Tuple::InsertAfter(label, made);
        label = made;
        label->label->flags_47 |= 8;
    }
    Tuple *target = caseTuple ? caseTuple->prev : branch->src->symbol->label;
    CaseNode *found = (CaseNode *)exitSwitch->cases;
    while (found && found->target != target)
        found = found->next;
    int value;
    if (found) {
        value = found->value;
        if (outerSwitch)
            for (CaseNode *c = (CaseNode *)outerSwitch->cases; c; c = c->next)
                ;
    } else {
        value = exitSwitch->cases ? ((CaseNode *)exitSwitch->cases)->value + 1 : 0;
        Tuple::MakeCaseListNext(exitSwitch, target, tlsContext.level, value, exitSwitch->cases);
        if (outerSwitch)
            Tuple::MakeCaseListNext(outerSwitch, target, tlsContext.level, value, outerSwitch->cases);
    }
    if (branch->kind == 0x11) {
        Tuple::ReplaceBranchTarget(branch, label, 0);
        branch->opcode = MapOpcode(0x54b + (branch->opcode == 0x54e));
        branch->flags |= 8;
        Tuple *except = Tuple::MakeExcept(0x578, g_103fa150);
        Tuple::InsertBefore(branch, except);
        except->field_3c_ptr = (void *)value;
    } else {
        caseTuple->field_14 = value;
        Tuple::ReplaceSwitchCaseTarget(caseTuple, label, 0);
    }
}
