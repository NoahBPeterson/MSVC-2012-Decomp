struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    tagSYM *root;
    char field_10[0x10];
    unsigned number;
    char field_24[0x64 - 0x24];
};

enum TyBaseType { TY_NONE, TY_BASE_MAX = 31 };
enum TyFEAlign { TY_ALIGN };

class TupleType {
public:
    unsigned bits;
    TupleType(TyBaseType base, unsigned short size) { Init(base, size, TY_ALIGN); }
    unsigned short Size() const { return bits & 0xfff; }
    TyBaseType Base() const { return (TyBaseType)((bits >> 12) & 31); }
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    char field_d[3];
    TupleType type;
    char field_14[0x14];
    union { tagSYM *reg; __int64 value; };
    Tuple *src;
    Tuple *dst;
};

extern __declspec(thread) tagSYM *tls_113f4;
// noalias: the call does not keep the address of `definition`, so its slot is free again after its last use.
__declspec(noalias) Tuple *PpSsaFindDef(Tuple *use, Tuple **definition);
tagSYM *RegGetSubReg(tagSYM *root, int width, int offset);

// Whether an operand is an integer constant. The original loads the kind before it compares it.
static __forceinline bool IsIntConst(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind == 7;
}

// A constant's value, read again for every comparison.
static __forceinline __int64 ValueOf(Tuple *t)
{
    __int64 value = t->value;
    __assume(t != 0);
    return value;
}

// @ 0x1019c060 forced 0~,12,33,34,1,2,3,4,5,6,7,8,9,10,11,28,29,30,31,32,13,14,15,16,17,18,19,20/21,22,23,24,25,26,27; shrinkwrap off; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; reg _instr$1 ecx; prio _instr$1 1; cse L16#2 off
int PpSsaLengthenCompare(Tuple *t, Tuple **out)
{
    if (2 != t->type.Size())
        return 0;
    Tuple *src = t->src;
    if (!IsIntConst(src->next) || src->kind != 1 || !src->reg || src->reg->kind != 1)
        return 0;
    Tuple *def;
    Tuple *instr = PpSsaFindDef(src, &def);
    if (!instr || def->type.Size() < 4)
        return 0;

    __int64 value = src->next->value;
    switch (instr->opcode) {
    case 0xa: {
        Tuple *first = instr->src;
        if (!IsIntConst(first->next) || ValueOf(first->next) > 127 || ValueOf(first->next) < 0)
            return 0;
        // The same constant range check follows a successful mask check.
    }
    case 0x160: case 0x162:
        if ((unsigned __int64)value > 127 || t->type.Base() == 1)
            return 0;
        break;
    case 0x15b: case 0x15d:
        // The two signed comparisons reject values below -128 and then the remaining negatives.
        if (value < -128 || value < 0 || t->type.Base() == 2)
            return 0;
        break;
    default:
        return 0;
    }

    t->src->next->type = src->type = t->type = TupleType(t->type.Base(), 4);
    Tuple *reg = t->src;
    reg->reg = RegGetSubReg(&tls_113f4[reg->reg->root->number], 32, 0);
    *out = t;
    return 1;
}
