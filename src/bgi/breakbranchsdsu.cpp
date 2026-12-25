// Copies the operands of a compare into temporaries and moves the compare to its branch.
enum tagMEMPOOL { POOL_0 };
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return bits & 0xfff; }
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
    int bits;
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
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static void Unlink(Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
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
struct tagFUNC { char field_0[0xe8]; unsigned flags; };
struct TLSSTATE { char field_0[0xdcc4]; tagFUNC *func; };
extern __declspec(thread) TLSSTATE tls_8;
// Copies an operand of the instruction into a temporary, and uses that.
static __forceinline void CopyOperand(Tuple *t, Tuple *leaf)
{
    Tuple *temp = Tuple::MakeTmpVar(leaf->type);
    if (temp->type.Size() >= 0x10) {
        TLSSTATE *state = &tls_8;
        __assume(state != 0);
        state->func->flags |= 8;
    }
    Tuple *copy = Tuple::MakeUnary(0x510, leaf->type, temp, Tuple::Copy(leaf, POOL_0), Tuple::InsertAfter, t);
    Tuple::ReplaceSrc(t, leaf, Tuple::Copy(copy->dst, POOL_0));
}
// The first source operand. The reference and the __assume are invented: they leave an empty place in the instruction
// list, and the first type argument is then far enough from the function's start to get ecx, the register `branch` came
// in.
static __forceinline Tuple *SrcOf(Tuple *t)
{
    Tuple *&src = t->src;
    __assume(&src != 0);
    return src;
}
// @ 0x101c5010 exact
void BreakBranchSDSU(Tuple *branch)
{
    Tuple *compare = SrcOf(branch)->next->sym->def;
    CopyOperand(compare, SrcOf(compare));
    CopyOperand(compare, SrcOf(compare)->next);
    Tuple::Unlink(compare);
    Tuple::InsertBefore(branch, compare);
}
