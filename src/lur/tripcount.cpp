// build: ltcg /Ob1
// Puts the code that computes a loop's trip count in front of the loop: (limit - first + step) / step, with the
// variants for the four comparisons, and a second zero-trip test where one is needed.
enum TyBaseType { TY_INT = 1 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };
struct tagSYMBOL;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType(TyBaseType base, unsigned short size) { Init(base, size, TY_ALIGN_DEFAULT); }
    static bool EquivType(const TupleType &a, const TupleType &b);
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};
struct BranchInfo {
    int field_0[0x14];
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition : 5;
    unsigned char field_f : 3;
    TupleType type;
    int field_14;
    Tuple *prev;
    int field_1c;
    int field_20;
    tagSYMBOL *symbol;              // 0x24
    union {
        BranchInfo *info;           // 0x28: of a branch
        __int64 value;              // 0x28: of a constant
    };
    Tuple *src;
    Tuple *dst;
    static int CmpLeafs(Tuple *a, Tuple *b);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpReg(TupleType type);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src,
                               void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeTmpCompare(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                 void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char condition, Tuple *label, Tuple *flags, Tuple *setter,
                             void (*insert)(Tuple *, Tuple *), Tuple *where);
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x37];
    Tuple *label;                   // 0x37
};
#pragma pack(pop)
struct tagBLOCK {
    char field_0[0x20];
    Tuple *last;                    // 0x20
};
struct tagLUR {
    char field_0[0x38];
    Tuple *first;                   // 0x38
    int field_3c;
    Tuple *limit;                   // 0x40
    Tuple *step;                    // 0x44
    Tuple *iv;                      // 0x48
};
struct tagLOOP {
    char field_0[0x18];
    tagBLOCK *latch;                // 0x18
    char field_1c[0x24];
    tagLUR *lur;                    // 0x40
};
struct ThreadState {
    char field_0[0x10734];
    int phase;                      // 0x10734
};
struct ThreadBlock {
    int field_0[2];
    ThreadState state;              // 0x8
};
__declspec(thread) ThreadBlock tls_0;
static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}
char *getmem(unsigned pool, unsigned size);
Tuple *LurGenBinary(unsigned long opcode, Tuple *dst, Tuple *a, Tuple *b, Tuple *where);
int LurNeedDuplicateZeroTripTest(tagLOOP *loop, unsigned char condition, unsigned char le, unsigned char lt,
                                 unsigned char ge, unsigned char gt);

__declspec(noinline) void TupleType::Init(TyBaseType base, unsigned short size, TyFEAlign)
{
    bits = (size & 0xfff) | ((base & 0x1f) << 12);
}

// Another caller, so that the link does not turn Init's arguments into constants.
void OtherTypes(TupleType *a, unsigned short size)
{
    *a = TupleType((TyBaseType)size, size);
}

static __forceinline unsigned short WordSize() { unsigned short word = 4; __assume(word != 0); return word; }
// @ 0x10173320 forced 0,2,3,5,7,10,12,13,18,19,20,22,8,6,4,14,15,16,17,11,21/1,9; conv ?LurNeedDuplicateZeroTripTest@@YIHPAUtagLOOP@@EEEEE@Z dead=5; frame align pad; reg _lur$1 ebx; reg _block$1 edi; spill t671; reg t635 ecx; reg t636 ecx; order 0 38 < 37
Tuple *LurInsertTripCountCode(tagLOOP *loop, tagBLOCK *block)
{
    Tuple *test = loop->latch->last->prev;
    tagLUR *lur = loop->lur;
    Tuple *first = lur->first;
    Tuple *limit = lur->limit;
    Tuple *step = lur->step;
    unsigned char le, lt, ge, gt;
    TupleType type(TY_INT, WordSize() < step->type.Size() ? 8 : WordSize());
    Tuple *branch = block->last->prev;
    Tuple *compare = branch->prev;
    Tuple *variable = compare->src;
    Tuple *iv = lur->iv;
    TupleType wanted(type);
    if (Tuple::CmpLeafs(iv, variable)) {
        // The variable is the second operand: every comparison is the other way round.
        le = 6;
        lt = 4;
        ge = 5;
        gt = 3;
    } else {
        le = 5;
        lt = 3;
        ge = 6;
        gt = 4;
    }
    Tuple *count = Tuple::MakeTmpReg(type);
    if (!TupleType::EquivType(first->type, wanted))
        first = Tuple::MakeTmpUnary(0x514, type, first, Tuple::InsertBefore, compare)->dst;
    if (!TupleType::EquivType(limit->type, wanted))
        limit = Tuple::MakeTmpUnary(0x514, type, limit, Tuple::InsertBefore, compare)->dst;
    if (LurNeedDuplicateZeroTripTest(loop, test->condition, le, lt, ge, gt)) {
        Tuple *copy = Tuple::MakeTmpCompare(0x53d, compare->type, compare->src, compare->src->next, Tuple::InsertBefore,
                                            compare);
        copy = Tuple::MakeBranch(branch->opcode, branch->condition, branch->src->symbol->label, copy->dst, copy,
                                 Tuple::InsertBefore, compare);
        if (State()->phase == 2) {
            copy->info = (BranchInfo *)getmem(0, sizeof(BranchInfo));
            *copy->info = *branch->info;
        }
    }
    Tuple *t;
    if (test->condition == le) {
        t = LurGenBinary(0x52d, 0, limit, first, compare);
        t = LurGenBinary(0x52c, 0, step, t->dst, compare);
        t = LurGenBinary(0x534, count, t->dst, step, compare);
    } else if (test->condition == lt) {
        t = LurGenBinary(0x52d, 0, limit, first, compare);
        __int64 value = step->value;
        t = LurGenBinary(0x52c, 0, Tuple::MakeIntConst(type, value - 1), t->dst, compare);
        t = LurGenBinary(0x534, count, t->dst, step, compare);
    } else if (test->condition == ge) {
        Tuple *negated = Tuple::MakeIntConst(type, -step->value);
        t = LurGenBinary(0x52d, 0, first, limit, compare);
        t = LurGenBinary(0x52c, 0, negated, t->dst, compare);
        t = LurGenBinary(0x534, count, t->dst, negated, compare);
    } else if (test->condition == gt) {
        Tuple *negated = Tuple::MakeIntConst(type, -step->value);
        t = LurGenBinary(0x52d, 0, first, limit, compare);
        __int64 value = negated->value;
        t = LurGenBinary(0x52c, 0, Tuple::MakeIntConst(type, value - 1), t->dst, compare);
        t = LurGenBinary(0x534, count, t->dst, negated, compare);
    } else
        return 0;
    return t->dst;
}
