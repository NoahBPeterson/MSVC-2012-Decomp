// Adds a multiplied operand to a strength-reduced instruction: a constant, or the induction variable's own copy, negated where needed.
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    void set_ssa_DefNo(unsigned number);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
};
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    Tuple *last;
};
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
// The value of a constant leaf.
static __forceinline __int64 Value(Tuple *leaf)
{
    return *(__int64 *)&leaf->field_28;
}
enum SR_Action { SR_0 = 0 };
struct tagBLOCK;
struct GSTATE {
    char field_0[0x114d4];
    int defCount;
};
extern __declspec(thread) GSTATE tls_8;
static __forceinline GSTATE *State()
{
    GSTATE *state = &tls_8;
    __assume(state != 0);
    return state;
}
extern const TupleType g_103e7fc0;
int LurFindVar(Tuple *leaf, Tuple **vars, int count);
Tuple *LurFindInIvHash(Tuple *def, tagBLOCK *block, int, SR_Action action);
Tuple *LurAddToIvHash(Tuple *def, TupleType type, int, SR_Action action);
// @ 0x1004ae50 forced 0,2,3,4,5,6,7,8,24,28,29,30,1,25,26,27,22,9,10,11,12,13,14,16,18,19,20,23,17/15,21
void LurStrengthReduceAppendSrc(Tuple *t, Tuple *leaf, TupleType type, Tuple **vars, int *count, tagBLOCK *block, SR_Action action)
{
    Tuple *iv = 0;
    __int64 value = 0;
    if (In(leaf->kind, 0x180))
        value = Value(leaf);
    else {
        iv = LurFindInIvHash(leaf->prev, block, 1, action);
        if (!iv)
            iv = LurAddToIvHash(leaf->prev, type, 1, action);
        if (!iv->prev) {
            int n = *count;
            if (!LurFindVar(leaf, vars, n)) {
                vars[n] = leaf->prev;
                ++*count;
            }
        }
    }
    if (action && t->opcode != 0x529 && t->opcode != 0x510) {
        Tuple *negated;
        if (In(leaf->kind, 0x180)) {
            if (value < 0)
                value = -value;
            negated = Tuple::MakeTmpUnary(0x50d, g_103e7fc0, Tuple::MakeIntConst(g_103e7fc0, value), 0, 0);
        } else {
            negated = Tuple::MakeTmpUnary(0x50d, type, iv, 0, 0);
            negated->src->prev = iv;
            negated->src->field_14 &= ~3;
        }
        negated->field_2c = t->field_2c;
        negated->dst->set_ssa_DefNo(++State()->defCount);
        negated->dst->field_14 = negated->dst->field_14 & ~1 | 2;
        negated->dst->prev = negated;
        Tuple *added = Tuple::AppendSrc(t, negated->dst);
        added->prev = negated->dst;
        added->field_14 &= ~3;
        return;
    }
    if (action && t->opcode == 0x510 && In(leaf->kind, 0x180)) {
        Tuple::AppendSrc(t, Tuple::MakeIntConst(type, 1i64 << (int)value));
        return;
    }
    if (In(leaf->kind, 0x180)) {
        if ((leaf->type.bits & 0x1f000) == 0x1000)
            value = (int)value;
        Tuple::AppendSrc(t, Tuple::MakeIntConst(type, value));
        return;
    }
    Tuple *added = Tuple::AppendSrc(t, iv);
    added->prev = iv;
    added->field_14 &= ~3;
}
