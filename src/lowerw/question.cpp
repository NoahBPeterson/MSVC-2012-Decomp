// build: ltcg
// Lowering of a conditional value (lowerw.obj).
#include "tuple.h"
#include "accessors.h"

struct tagSYM;
struct tagSYMBOL;
struct tagFUNC;



struct tagSYM {
    char field_0[0x18];
    Tuple *definition;
};
CHECKED_READ(definition)
CHECKED_READ(line)

extern TupleType g_103fa10c, g_103fa134;

tagSYMBOL *newlabel();
void WvmLoLabel(Tuple *);
void WvmLoOperand(tagFUNC *, Tuple *);
Tuple *WvmMakeBranch(unsigned long, TupleType, unsigned char, Tuple *);
Tuple *WvmMakeInstr(unsigned long, TupleType);
Tuple *WvmMakeUnary(unsigned long, TupleType, Tuple *);

static __forceinline unsigned short SizeOf(const TupleType &type)
{
    return (unsigned short)type.bits & 0xfff;
}

// Stand-in: like the real one it leaves edx alone, where the caller keeps the relation.
__declspec(noinline) unsigned long WvmMapCondcodeToOpcode(Tuple *t, TupleType type)
{
    if (t->opcode_u32 == 0x552)
        return t->relation;
    return type.BaseType() == 2 ? 0x62f : 0x62b;
}

static __forceinline Tuple *MakeLabelAt(Tuple *t)
{
    Tuple *label = Tuple::MakeLabel(newlabel());
    label->line = Read_line(t);
    return label;
}

// @ 0x101f3590 forced frame align pad; cse L11#2 off; reg s414 eax; reg s395 esi; reg _cond$1#1 ecx
void WvmLoQuestion(tagFUNC *func, Tuple *t)
{
    Tuple *cond = t->src;
    Tuple *whenTrue = cond->next;
    Tuple *whenFalse = whenTrue->next;
    TupleType type = t->type;
    TupleType condType = Read_definition(cond->sym)->type;
    int isInteger = (1 << type.BaseType()) & 0x1e;

    if (isInteger && whenTrue->kind == 7 && whenFalse->kind == 7 && SizeOf(whenTrue->type) <= 4
        && SizeOf(whenFalse->type) <= 4 && whenTrue->access == 1 && whenFalse->access == 0) {
        Tuple *compare = Read_definition(cond->sym);
        if (compare->opcode_u32 == 0x53d
            && (t->relation == 1 || t->relation == 4 || t->relation == 8 || t->relation == 3 || t->relation == 7)) {
            WvmLoOperand(func, compare->src);
            WvmLoOperand(func, compare->src->next);
            unsigned long opcode;
            switch (t->relation) {
            case 1:
                opcode = 0x622;
                break;
            case 3:
                opcode = ((1 << condType.BaseType()) & 0x1e) && condType.BaseType() != 1 ? 0x626 : 0x625;
                break;
            case 4:
                opcode = ((1 << condType.BaseType()) & 0x1e) && condType.BaseType() != 1 ? 0x624 : 0x623;
                break;
            case 7:
                opcode = 0x626;
                break;
            case 8:
                opcode = 0x624;
                break;
            }
            WvmMakeInstr(opcode, type);
            return;
        }
    }

    Tuple *trueLabel = MakeLabelAt(t);
    if (isInteger && whenTrue->kind == 7 && whenFalse->kind == 7 && SizeOf(whenTrue->type) <= 4
        && SizeOf(whenFalse->type) <= 4) {
        unsigned long opcode = 0;
        if (whenTrue->access == -whenFalse->access)
            opcode = 0x668;
        else if (whenTrue->access == ~whenFalse->access)
            opcode = 0x667;
        if (opcode) {
            WvmMakeUnary(0x5f2, g_103fa10c, Tuple::MakeIntConst(g_103fa10c, whenTrue->access));
            WvmLoOperand(func, t->src);
            WvmMakeBranch(WvmMapCondcodeToOpcode(t, condType), condType, t->relation, trueLabel);
            WvmMakeInstr(opcode, g_103fa10c);
            WvmLoLabel(trueLabel);
            return;
        }
    }
    Tuple *endLabel = MakeLabelAt(t);
    WvmLoOperand(func, t->src);
    WvmMakeBranch(WvmMapCondcodeToOpcode(t, condType), condType, t->relation, trueLabel);
    WvmLoOperand(func, t->src->next->next);
    WvmMakeBranch(0x627, g_103fa134, 0, endLabel);
    WvmLoLabel(trueLabel);
    WvmLoOperand(func, t->src->next);
    WvmLoLabel(endLabel);
}

