// build: ltcg
// Turns a multiply by a constant into a cheaper shift/lea/add sequence.
struct msnode {
    msnode *from;        // 0x00
    int field_4;         // 0x04
    __int64 value;       // 0x08
    unsigned cost;       // 0x10
    int operation;       // 0x14
    msnode *next;        // 0x18
};

class Tuple;

struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;  // 0x08
    char field_9[0x0f];
    Tuple *def;          // 0x18
};

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                 // 0x04
    int opcode;                  // 0x08
    unsigned char kind;          // 0x0c
    char field_d[3];
    TupleType type;              // 0x10
    int field_14;
    Tuple *prev;                 // 0x18
    unsigned operandFlags;       // 0x1c
    int field_20;
    tagSYM *sym;                 // 0x24
    union {
        tagSYM *reg;             // 0x28, a register operand
        __int64 value;           // 0x28, an integer constant
    };
    Tuple *src;                  // 0x30
    Tuple *dst;                  // 0x34

    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src,
                               void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *Volatilize(Tuple *t, int mode);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *leaf);
    static void RemoveSrc(Tuple *t, Tuple *src);
    static void CopyDebugTags(Tuple *to, Tuple *from);
    unsigned __int64 Value() const { return value; }
};

extern TupleType g_103e81bc;
extern __declspec(thread) msnode **tls_f600;

enum {
    KIND_REG = 1,
    OPERAND_VOLATILE = 0x100,
    OPASSIGN = 0x510,
    NOT_CHEAPER = 0x7fffffff,
};

msnode *MsFindSequence(__int64 value, unsigned budget);
msnode *MsLookup(msnode **table, __int64 value);
unsigned long MapOpcode(unsigned long opcode);

// The matched bodies of cost.cpp and makeodd.cpp: the caller depends on what they read.
__declspec(noinline) unsigned MsEstimateCost(Tuple *t, __int64 value)
{
    return 2;
}

__declspec(noinline) __int64 MsMakeOdd(__int64 n, __int64 *shift)
{
    __int64 count = 0;
    do {
        n /= 2;
        count++;
    } while (!(n & 1));
    *shift = count;
    return n;
}

// A stand-in for the body of subq_10195b80.cpp: like it, it does not keep the address of the caller's local,
// so the local can share a stack slot.
__declspec(noinline) __int64 MsEmitCode(msnode *seq, Tuple **local, Tuple *t)
{
    if (seq->from) {
        MsEmitCode(seq->from, local, t);
        *local = Tuple::MakeTmpUnary(0x516, t->type, *local, Tuple::InsertBefore, t)->dst;
    }
    return seq->value;
}

// The body of emit_shift.cpp, here for the same reason.
__declspec(noinline) void MsEmitShift(__int64 target, __int64 value, Tuple **result, Tuple *where)
{
    unsigned shift = 0;
    do {
        value <<= 1;
        ++shift;
    } while (target != value);
    if (shift <= 3) {
        MsEmitCode(MsLookup(tls_f600, 1i64 << shift), result, where);
    } else {
        Tuple *count = Tuple::MakeIntConst(g_103e81bc, shift);
        *result = Tuple::MakeTmpBinary(0x530, where->type, *result, count, Tuple::InsertBefore, where)->dst;
    }
}

// Copies the multiplicand to a temporary unless it is a register variable that has one definition.
static __forceinline void CopyOperand(Tuple *t)
{
    Tuple *s = t->src;
    if (s->kind == KIND_REG && s->reg && s->sym->kind == 3 && s->sym->def)
        return;
    Tuple *copy = Tuple::MakeTmpUnary(OPASSIGN, s->type, s, Tuple::InsertBefore, t);
    if (t->src->operandFlags & OPERAND_VOLATILE)
        Tuple::Volatilize(copy, 0);
    Tuple::ReplaceSrc(t, t->src, copy->dst);
}

// @ 0x10195730 forced 0,3,4,17,18,19,20,21,22,23,24,28,30,25,27,5,29,6,7,8,9,10,11,13,14,15,16,1,2/12,26; recalc k0 on; reg t373 edx; reg t319 ecx; reg t380 eax
int __fastcall MsGenMulShift(Tuple *t)
{
    __int64 m = t->src->next->Value();
    if ((t->src->next->Value() & 0xffffffff00000000ui64) != 0 && (m & (m - 1)) != 0)
        m = (int)m;
    if (m == 0)
        return NOT_CHEAPER;
    int budget = MsEstimateCost(t, m);
    msnode *seq;
    if (m & 1) {
        seq = MsFindSequence(m, budget);
        if (!seq->from || seq->cost >= (unsigned)budget)
            return NOT_CHEAPER;
        CopyOperand(t);
        Tuple *local = t->src;
        MsEmitCode(seq, &local, t);
        Tuple::RemoveSrc(t, t->src->next);
        if (t->src != local)
            Tuple::ReplaceSrc(t, t->src, local);
        Tuple::CopyDebugTags(t->prev, t);
        t->opcode = MapOpcode(OPASSIGN);
        return seq->cost;
    } else {
        __int64 shift;
        __int64 odd = MsMakeOdd(m, &shift);
        int remaining = budget - 1;
        if (remaining <= 0)
            return NOT_CHEAPER;
        seq = MsFindSequence(odd, remaining);
        if (!seq || !seq->from || seq->cost >= (unsigned)budget)
            return NOT_CHEAPER;
        CopyOperand(t);
        Tuple *local = t->src;
        MsEmitShift(m, MsEmitCode(seq, &local, t), &local, t);
        Tuple::RemoveSrc(t, t->src->next);
        Tuple::ReplaceSrc(t, t->src, local);
        Tuple::CopyDebugTags(t->prev, t);
        t->opcode = MapOpcode(OPASSIGN);
        return seq->cost;
    }
}
