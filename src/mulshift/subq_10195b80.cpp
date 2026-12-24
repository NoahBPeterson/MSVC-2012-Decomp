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
struct TupleType {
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
// @ 0x10195b80 open 91% layout: the logic and the calls are the whole function; with frame align on and MsCreateRealCopy's third argument dropped (conv dead=2) what is left is block order, the stack slots of val and which tails are shared. The bodies of cases 2, 3 and 4 stand apart at 0x102ae028, which the function list has as a function of its own
__int64 MsEmitCode(msnode *n, Tuple **pp, Tuple *t)
{
    __int64 val = n->val;
    Tuple *copy;
    int shift;

    // `break` leaves the switch for the plain shift, `continue` leaves the block for the shift and add.
    do {
        switch (n->op) {
        case MO_NONE:
            return val;
        case MO_NEG:
            MsEmitCode(n->prev, pp, t);
            *pp = Tuple::MakeTmpUnary(0x516, t->type, *pp, Tuple::InsertBefore, t)->dst;
            return val;
        case MO_ADDSH:
            MsCreateRealCopy(pp, &copy, 0);
            MsEmitShift(val - 1, MsEmitCode(n->prev, pp, t), pp, t);
            *pp = Tuple::MakeTmpBinary(0x52c, t->type, *pp, copy, Tuple::InsertBefore, t)->dst;
            return val;
        case MO_SUBSH:
            MsCreateRealCopy(pp, &copy, 0);
            MsEmitShift(val + 1, MsEmitCode(n->prev, pp, t), pp, t);
            *pp = Tuple::MakeTmpBinary(0x52d, t->type, *pp, copy, Tuple::InsertBefore, t)->dst;
            return val;
        case MO_RSUBSH:
            MsCreateRealCopy(pp, &copy, 0);
            MsEmitShift(1 - val, MsEmitCode(n->prev, pp, t), pp, t);
            *pp = Tuple::MakeTmpBinary(0x52d, t->type, *pp, copy, Tuple::InsertBefore, t)->dst;
            *pp = Tuple::MakeTmpUnary(0x516, t->type, *pp, Tuple::InsertBefore, t)->dst;
            return val;
        case MO_LEA2:
            shift = 1;
            break;
        case MO_LEA4:
            shift = 2;
            break;
        case MO_LEA8:
            shift = 3;
            break;
        case MO_LEA3:
            shift = 1;
            continue;
        case MO_LEA5:
            shift = 2;
            continue;
        case MO_LEA9:
            shift = 3;
            continue;
        default:
            __assume(0);
        }
        MsEmitCode(n->prev, pp, t);
        *pp = Tuple::MakeTmpBinary(0x530, t->type, *pp, Tuple::MakeIntConst(g_103e81c0, shift),
                                   Tuple::InsertBefore, t)->dst;
        return val;
    } while (0);

    MsEmitCode(n->prev, pp, t);
    MsCreateRealCopy(pp, &copy, 0);
    Tuple *shifted = Tuple::MakeTmpBinary(0x530, t->type, *pp, Tuple::MakeIntConst(g_103e81c0, shift),
                                          Tuple::InsertBefore, t);
    *pp = Tuple::MakeTmpBinary(0x52c, t->type, copy, shifted->dst, Tuple::InsertBefore, t)->dst;
    return val;
}
