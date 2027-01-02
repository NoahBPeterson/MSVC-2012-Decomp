// A return inside a __try whose value must survive the local unwind: the value goes to a new variable, the
// unwind's continuation becomes a new label in front of the return, and the return is moved behind that label.
#include "context.h"
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

enum tagMEMPOOL { PoolZero };
class Tuple;
struct tagSYMBOL;

// The copy is in line in the original.
#define TUPLETYPE_COPY __forceinline
#include "symbol.h"

// What this function reads and writes of a label's symbol.
#pragma pack(push, 1)
struct LabelSym {
    char field_0[0x37];
    Tuple *label;                  // 0x37
    int field_3b;                  // 0x3b
    char field_3f[8];
    unsigned short field_47 : 1;   // 0x47
};
#pragma pack(pop)

int __fastcall iltype(TupleType);
tagSYMBOL *__fastcall newname(unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long);
tagSYMBOL *__fastcall newlabel();
Tuple *__fastcall SduTreeTop(Tuple *);

extern TupleType g_103f3360;

static __forceinline int IsWvm(CContext *state)
{
    __assume(state != 0);
    _ReadWriteBarrier();
    return state->managed;
}

static __forceinline bool isPowerOfTwo(unsigned nonzero)
{
    return !(nonzero & (nonzero - 1));
}

// A multi-byte type that a register can hold.
static __forceinline bool IsRegisterSized(const TupleType *type)
{
    return (type->BaseType() == 6 || type->BaseType() == 7) && type->ShortSize() != 0 && type->ShortSize() <= 8
        && isPowerOfTwo(type->ShortSize()) && !IsWvm(&tlsContext);
}

// @ 0x101e4300 forced frame align on; conv ?MakeLabelRef@Tuple@@SIPAV1@PAV1@H@Z dead=1; reg t477 ecx
Tuple *__fastcall RgnMakeReturnStubForLocalUnwind(Tuple *unwind, Tuple *ret, Tuple *after)
{
    Tuple *var = Tuple::MakeUserVar(newname(iltype(ret->type), ret->type.ShortSize(), 1, PoolZero, 4, 0));
    Tuple *top = SduTreeTop(unwind);
    if (ret->type.IsMultiByte() && !IsRegisterSized(&ret->type))
        Tuple::MakeMbUnary(0x525, ret->type, var, ret->src,
                           Tuple::MakeIntConst(g_103f3360, (int)ret->type.ShortSize()), Tuple::InsertAfter, top);
    else
        Tuple::MakeUnary(0x510, ret->type, var, ret->src, Tuple::InsertAfter, top);
    Tuple::ReplaceSrc(ret, ret->src, var);

    Tuple *def = unwind->src->sym->def;
    Tuple *target = ((LabelSym *)def->src->sym)->label;
    Tuple *prev = Tuple::FindPrevInstr(target);
    Tuple *where;
    if (Tuple::HasFallThrough(prev))
        where = Tuple::MakeBranch(0x547, 0, target, 0, 0, Tuple::InsertAfter, prev);
    else
        where = prev;
    Tuple *label = Tuple::MakeLabel(newlabel());
    ((LabelSym *)label->labelSym)->field_3b = -1;
    ((LabelSym *)label->labelSym)->field_47 = 1;
    Tuple::InsertBefore(Tuple::FindNextLabelOrInstr(where), label);
    Tuple *old = def->src;
    Tuple::ReplaceSrc(def, old, Tuple::MakeLabelRef(label, 0));

    Tuple *result = after;
    Tuple *next = Tuple::FindNextLabelOrInstrBB(after->prev);
    if (next) {
        result = next;
        if (next->opcode_u32 == 0x547) {
            Tuple::ReplaceBranchTarget(next, label, 0);
            result = next->next;
        }
    }
    Tuple::MoveAfter(label, ret);
    return result;
}
