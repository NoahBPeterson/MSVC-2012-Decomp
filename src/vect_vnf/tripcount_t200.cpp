// Generation of the trip count for a vectorised loop: (last - first + step) / step, or a question that gives zero for
// a loop that does not run.
struct tagSYMBOL;
struct tagPROBEINFO;
struct LoopRecord;

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
    static bool EquivType(const TupleType &a, const TupleType &b);
};

struct tagSYM;

class Tuple {
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);

    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;    // 0xf
    TupleType type;             // 0x10
    int field_14;
    Tuple *prev;                // 0x18
    unsigned operandFlags;      // 0x1c
    int field_20;
    tagSYM *sym;                // 0x24
    tagPROBEINFO *probe;        // 0x28: a branch's
    int field_2c;
    Tuple *src;
    Tuple *dst;
    int field_38;
    LoopRecord *loopInfo;       // 0x3c: a loop tuple's

    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *UseLeaf(Tuple *t);
    static Tuple *ChangeLeafType(Tuple *t, TupleType type);
    static Tuple *MakeTmpVar(TupleType type);
    static Tuple *MakeTmpBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b, Insert insert, Tuple *where);
    static Tuple *MakeBinary(unsigned long op, TupleType type, Tuple *dst, Tuple *a, Tuple *b, Insert insert, Tuple *where);
    static Tuple *MakeUnary(unsigned long op, TupleType type, Tuple *dst, Tuple *a, Insert insert, Tuple *where);
    static Tuple *MakeTmpUnary(unsigned long op, TupleType type, Tuple *a, Insert insert, Tuple *where);
    static Tuple *MakeTmpCompare(unsigned long op, TupleType type, Tuple *a, Tuple *b, Insert insert, Tuple *where);
    static Tuple *MakeTmpQuestion(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *cond,
                                  unsigned char condition, Insert insert, Tuple *where);
    static Tuple *MakeLabel(tagSYMBOL *sym);
    static Tuple *MakeBranch(unsigned long op, unsigned char condition, Tuple *label, Tuple *src, Tuple *setter,
                             Insert insert, Tuple *where);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void Free(Tuple *t);
    static void Remove(Tuple *t, int how);
};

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

// The part of the compiler's thread-local state from offset 8 on.
struct ThreadState {
    char field_0[0x10734];
    int profileMode;
};
extern __declspec(thread) ThreadState tls_8;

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
            ThreadState *state = &tls_8;
            __assume(state != 0);
            if (state->profileMode == 2) {
                branch->probe = (tagPROBEINFO *)getmem(0, sizeof(tagPROBEINFO));
                *branch->probe = *loop->loopInfo->probe;
                branch->probe->condition = branch->condition & 0x1f;
            }
        }
    }
    return result->dst;
}
