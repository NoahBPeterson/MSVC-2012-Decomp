// MscQuestionToAbs from misc.obj: x < 0 ? -x : x becomes the intrinsic for the absolute value.

struct tagSYM;
struct tagSYMBOL { char field_0[0x10]; int field_10; };
struct s_realt;
class Tuple;
typedef void (__fastcall *INSERTFN)(Tuple *, Tuple *);

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned short field_e;
    TupleType type;                 // 0x10
    char field_14[0x10];
    union { tagSYM *sym; char real[4]; };   // 0x24
    __int64 value;                  // 0x28
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;
    unsigned char condition;        // 0x3c

    static int CmpLeafs(Tuple *a, Tuple *b);
    static int CmpInstrs(Tuple *a, Tuple *b);
    static Tuple *UnlinkDst(Tuple *t, Tuple *dst);
    static Tuple *UnlinkSrc(Tuple *t, Tuple *src);
    static Tuple *AppendDst(Tuple *t, Tuple *dst);
    static void InsertBefore(Tuple *t, Tuple *where);
    static Tuple *MakeTmpReg(TupleType type);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src, INSERTFN insert, Tuple *where);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src, INSERTFN insert,
                            Tuple *where);
    static Tuple *MakeIntrinsic(unsigned long opcode, TupleType type, Tuple *dst, Tuple *a, Tuple *b, Tuple *c,
                                Tuple *d, unsigned short intrinsic, INSERTFN insert, Tuple *where);
};

struct tagSYM {
    TupleType type;                 // 0x00
    char field_4[8];
    tagSYMBOL *symbol;              // 0x0c
    char field_10[8];
    Tuple *definition;              // 0x18
};

extern s_realt Flzero;
extern "C" int _FMexact_match(void *a, const s_realt *b);
int MdmHoistIntrinsicCalls(unsigned short intrinsic);
void SduRemoveTree(Tuple *t);
void SymSetSyDef(tagSYM *sym, Tuple *definition);

static __forceinline int IsRegister(Tuple *leaf)
{
    int mask = 1 << leaf->kind & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsDefined(Tuple *leaf)
{
    tagSYM *sym = leaf->sym;
    bool defined = sym->definition != 0;
    __assume(sym != 0);             // after these two the symbol and its definition are read again
    __assume(leaf != 0);
    return defined;
}

static __forceinline void SetDefinition(Tuple *leaf, Tuple *definition)
{
    if (leaf->sym->symbol->field_10)
        SymSetSyDef(leaf->sym, definition);
    else
        leaf->sym->definition = definition;
}

// The same, but the leaf's symbol is read again for the call or the store.
static __forceinline void SetNewDefinition(Tuple *leaf, Tuple *definition)
{
    if (leaf->sym->symbol->field_10) {
        _ReadWriteBarrier();
        SymSetSyDef(leaf->sym, definition);
    } else {
        _ReadWriteBarrier();
        leaf->sym->definition = definition;
    }
}

// @ 0x1018ed30 open 93% regalloc: with a guessed profile (counts), speed off, frame align pad, MakeIntrinsic's first argument dead, the block order and the registers of eight variables forced, two places differ: the original copies `yes` to eax before it reads `no`, and it stores `negation` once after the if instead of in both arms; a second variable for either and the order of the assignments did not give that
// Without `apply` it only says whether the question can be replaced.
int MscQuestionToAbs(Tuple *t, int apply, Tuple **result)
{
    Tuple *dst = t->dst;
    Tuple *test = t->src;
    Tuple *yes = test->next;
    Tuple *no = yes->next;
    unsigned char condition = t->condition;
    Tuple *negation, *leaf;
    if (condition == 1)
        return 0;
    if (condition == 2)
        return 0;
    if (IsRegister(yes) &&
        IsDefined(yes) &&
        yes->sym->definition->opcode == 0x516) {
        negation = yes->sym->definition;
        leaf = no;
    } else if (IsRegister(no) &&
        IsDefined(no) &&
        no->sym->definition->opcode == 0x516) {
        negation = no->sym->definition;
        leaf = yes;
    } else {
        return 0;
    }

    Tuple *left = test->sym->definition->src;
    Tuple *right = left->next;
    Tuple *zero, *other;
    if (left->kind == 7) {
        if (left->value)
            return 0;
        zero = left;
        other = right;
    } else if (right->kind == 7) {
        if (right->value)
            return 0;
        zero = right;
        other = left;
    } else if (left->kind == 8) {
        if (!_FMexact_match(left->real, &Flzero))
            return 0;
        zero = left;
        other = right;
    } else if (right->kind == 8) {
        if (!_FMexact_match(right->real, &Flzero))
            return 0;
        zero = right;
        other = left;
    } else {
        return 0;
    }
    if (!other)
        return 0;

    if (Tuple::CmpLeafs(leaf, negation->src) ||
        Tuple::CmpLeafs(leaf, other)) {
        if (!IsRegister(leaf))
            return 0;
        tagSYM *symbol = leaf->sym;
        if (!symbol->definition)
            return 0;
        if (!IsRegister(negation->src))
            return 0;
        if (!IsDefined(negation->src))
            return 0;
        if (!IsRegister(other))
            return 0;
        if (!IsDefined(other))
            return 0;
        if (Tuple::CmpInstrs(symbol->definition, negation->src->sym->definition))
            return 0;
        if (Tuple::CmpInstrs(leaf->sym->definition, other->sym->definition))
            return 0;
    }

    unsigned short intrinsic;
    switch (leaf->type.bits) {
    case 0x1001: intrinsic = 0xd; break;
    case 0x1002: intrinsic = 0xe; break;
    case 0x1004: intrinsic = 0xf; break;
    case 0x1008: intrinsic = 0x32f; break;
    case 0x2001: intrinsic = 0xd; break;
    case 0x2002: intrinsic = 0xe; break;
    case 0x2004: intrinsic = 0xf; break;
    case 0x2008: intrinsic = 0x32f; break;
    case 0x5004: intrinsic = 0x10; break;
    case 0x5008: intrinsic = 0x11; break;
    default: __assume(0);
    }
    if (MdmHoistIntrinsicCalls(intrinsic))
        return 0;
    if (!apply)
        return 1;

    int negate = 0;
    if (condition == 4 ||
        condition == 6) {
        if (zero == right) {
            if (leaf == no)
                negate = 1;
        } else {
            if (leaf == yes)
                negate = 1;
        }
    } else {
        if (zero == right) {
            if (leaf == yes)
                negate = 1;
        } else {
            if (leaf == no)
                negate = 1;
        }
    }

    Tuple::UnlinkDst(t, dst);
    Tuple::UnlinkSrc(t, leaf);
    Tuple *value = Tuple::MakeTmpUnary(0x50d, leaf->type, leaf, Tuple::InsertBefore, t);
    Tuple *instr = Tuple::MakeIntrinsic(0, leaf->type, dst, value->dst, 0, 0, 0, intrinsic, Tuple::InsertBefore, t);
    if (negate) {
        Tuple::UnlinkDst(instr, dst);
        Tuple::AppendDst(instr, Tuple::MakeTmpReg(leaf->type));
        SetNewDefinition(instr->dst, instr);
        instr = Tuple::MakeUnary(0x516, leaf->type, dst, instr->dst, Tuple::InsertBefore, t);
    }
    SetDefinition(instr->dst, instr);
    *result = instr;
    SduRemoveTree(t);
    return 1;
}
