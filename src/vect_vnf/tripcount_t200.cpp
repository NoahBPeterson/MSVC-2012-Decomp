// Generation of the trip count for a vectorised loop: (last - first + step) / step, or a question that gives zero for
// a loop that does not run.
#include "context.h"
#include "symbol.h"
struct tagSYMBOL;
struct tagPROBEINFO;
struct LoopRecord;

struct tagPROBEINFO {
    char field_0[0x15];
    unsigned char condition;
    char field_16[0x3a];
};

// The loop record reached from the loop tuple's field_3c.
struct LoopRecord {
    char field_0[0xb8];
    tagPROBEINFO *probe;
};

tagSYMBOL *__fastcall newlabel();
int __fastcall QuesNoJumpsNeeded(Tuple *t);
char *__fastcall getmem(unsigned pool, unsigned size);

static __forceinline Tuple *UseWithoutFlag(Tuple *t)
{
    Tuple *leaf = Tuple::UseLeaf(t);
    leaf->operandFlags &= ~0x40;
    return leaf;
}

// @ 0x101a6f10 forced 0,1,2,4,5,7,9,10,11,12,17,6,3/8,13,14,15,16; frame align on; recalc t671 on; reg sum edi; reg zero ebx; spill zero#2; reg s795 esi; reg t624 eax; reg t635 ecx; reg s801 edx; conv ?MakeTmpQuestion@Tuple@@SIPAV1@KVTupleType@@PAV1@11EP6IX11@Z1@Z dead=0; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1
Tuple *__fastcall VNF_GenerateTripCount(Tuple *loop, Tuple *first, Tuple *last, __int64 step, TupleType type,
                                        bool exclusive, bool zeroTrip, Tuple *where)
{
    bool negative = step < 0;
    Tuple *zero = Tuple::MakeIntConst(type, 0);
    Tuple *stride = Tuple::MakeIntConst(type, step);
    if (!TupleType::EquivType(first->type, type))
        first = Tuple::ChangeLeafType(UseWithoutFlag(first), type);
    if (!TupleType::EquivType(last->type, type))
        last = Tuple::ChangeLeafType(UseWithoutFlag(last), type);
    Tuple *sum = Tuple::MakeTmpBinary(0x52d, type, last, first, Tuple::InsertBefore, where)->dst;
    sum = Tuple::MakeTmpBinary(0x52c, type, sum, stride, Tuple::InsertBefore, where)->dst;
    if (!exclusive) {
        int positive = !negative;
        sum = Tuple::MakeTmpBinary(0x52c + positive, type, sum, Tuple::MakeIntConst(type, 1), Tuple::InsertBefore, where)->dst;
    }
    Tuple *result;
    if (!zeroTrip) {
        result = Tuple::MakeTmpBinary(0x534, type, sum, stride, Tuple::InsertBefore, where);
    } else {
        Tuple *quotient = Tuple::MakeTmpVar(type);
        Tuple *count = Tuple::MakeBinary(0x534, type, quotient, sum, stride, Tuple::InsertBefore, where);
        Tuple *compare = Tuple::MakeTmpCompare(0x53d, type, count->dst, zero, Tuple::InsertBefore, where);
        result = Tuple::MakeTmpQuestion(0x546, type, compare->dst, zero, count->dst, 3, Tuple::InsertBefore, where);
        if (!QuesNoJumpsNeeded(result)) {
            Tuple *isZero = Tuple::MakeLabel(newlabel());
            Tuple *done = Tuple::MakeLabel(newlabel());
            Tuple *var = Tuple::MakeTmpVar(type);
            Tuple *branch = Tuple::MakeBranch(0x546, 3, isZero, compare->dst, compare, Tuple::InsertBefore, where);
            Tuple::MakeUnary(0x510, type, var, count->dst, Tuple::InsertBefore, where);
            Tuple::MakeBranch(0x547, 0, done, 0, 0, Tuple::InsertBefore, where);
            Tuple::InsertBefore(where, isZero);
            Tuple::MakeUnary(0x510, type, var, zero, Tuple::InsertBefore, where);
            Tuple::InsertBefore(where, done);
            Tuple::Remove(result, 0);
            result = Tuple::MakeTmpUnary(0x510, type, var, Tuple::InsertBefore, where);
            CContext *state = &tlsContext;
            __assume(state != 0);
            if (state->profileMode == 2) {
                branch->probe = (tagPROBEINFO *)getmem(0, sizeof(tagPROBEINFO));
                *branch->probe = *((LoopRecord *)loop->field_3c)->probe;
                branch->probe->condition = branch->condition & 0x1f;
            }
        }
    }
    return result->dst;
}
