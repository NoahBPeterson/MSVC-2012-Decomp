struct msnode;
enum MulOp {
    MO_NONE = 0,
    MO_NEG = 1,
    MO_ADDSH = 2,
    MO_SUBSH = 3,
    MO_RSUBSH = 4,
    MO_LEA2 = 8,
    MO_LEA3,
    MO_LEA4,
    MO_LEA5,
    MO_LEA8,
    MO_LEA9
};
struct msnode {
    msnode *prev;       // +0
    int field_4;
    __int64 val;        // +8
    unsigned cost;      // +0x10
    MulOp op;           // +0x14
    msnode *next;       // +0x18
};
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    char field_0[0x10];
    TupleType type;
    char field_14[0x1c];
    Tuple *src;
    Tuple *dst;
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
};
extern TupleType g_103e81c0;
void MsCreateRealCopy(Tuple **, Tuple **, int);
__int64 MsEmitCode(msnode *, Tuple **, Tuple *);
void MsEmitShift(__int64, __int64, Tuple **, Tuple *);

// Emits the instructions for a mul/shift sequence: first those of the node it is built from, then this
// node's own step. Returns the multiplier that *pp has been multiplied by.
// @ 0x10195b80 forced 0,1,18,9,10,15,16,17,8,7,11,14,12,13,2/3,5,4,6; frame align on; conv ?MsCreateRealCopy@@YIXPAPAVTuple@@0H@Z dead=2
__int64 MsEmitCode(msnode *n, Tuple **pp, Tuple *t)
{
    // Without the promise that nothing else reads through it, c2 keeps the store of the difference ahead of the
    // read of t->type.
    Tuple **__restrict place = pp;
    __int64 val = n->val;
    Tuple *copy;
    Tuple *last;
    int shift;

    // Three cases share each of the last two bodies: `if (0)` jumps over the other cases' shifts.
    switch (n->op) {
    case MO_NONE:
        return val;
    case MO_NEG:
        MsEmitCode(n->prev, pp, t);
        last = Tuple::MakeTmpUnary(0x516, t->type, *place, Tuple::InsertBefore, t);
        break;
    case MO_ADDSH:
        MsCreateRealCopy(pp, &copy, 0);
        MsEmitShift(val - 1, MsEmitCode(n->prev, pp, t), pp, t);
        last = Tuple::MakeTmpBinary(0x52c, t->type, *place, copy, Tuple::InsertBefore, t);
        break;
    case MO_SUBSH:
        MsCreateRealCopy(pp, &copy, 0);
        MsEmitShift(val + 1, MsEmitCode(n->prev, pp, t), pp, t);
        last = Tuple::MakeTmpBinary(0x52d, t->type, *place, copy, Tuple::InsertBefore, t);
        break;
    case MO_RSUBSH:
        MsCreateRealCopy(pp, &copy, 0);
        MsEmitShift(1 - val, MsEmitCode(n->prev, pp, t), pp, t);
        *place = Tuple::MakeTmpBinary(0x52d, t->type, *place, copy, Tuple::InsertBefore, t)->dst;
        last = Tuple::MakeTmpUnary(0x516, t->type, *place, Tuple::InsertBefore, t);
        break;
    case MO_LEA2:
        shift = 1;
        if (0) {
    case MO_LEA4:
            shift = 2;
        }
        if (0) {
    case MO_LEA8:
            shift = 3;
        }
        MsEmitCode(n->prev, pp, t);
        last = Tuple::MakeTmpBinary(0x530, t->type, *place, Tuple::MakeIntConst(g_103e81c0, shift),
                                   Tuple::InsertBefore, t);
        break;
    case MO_LEA3:
        shift = 1;
        if (0) {
    case MO_LEA5:
            shift = 2;
        }
        if (0) {
    case MO_LEA9:
            shift = 3;
        }
        MsEmitCode(n->prev, pp, t);
        MsCreateRealCopy(pp, &copy, 0);
        {
            Tuple *shifted = Tuple::MakeTmpBinary(0x530, t->type, *place, Tuple::MakeIntConst(g_103e81c0, shift),
                                   Tuple::InsertBefore, t);
            last = Tuple::MakeTmpBinary(0x52c, t->type, copy, shifted->dst, Tuple::InsertBefore, t);
        }
        break;
    default:
        __assume(0);
    }
    *place = last->dst;
    return val;
}
