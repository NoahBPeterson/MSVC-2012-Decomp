// Turning a memory-block operation into a plain operation (kind 0xc) on a 16-bit type.
struct tagSYM {
    char field_0[8];
    unsigned char field_8;
};
enum TyBaseType { TY_I1 = 2 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    void __thiscall Init(TyBaseType, unsigned short, TyFEAlign);
};

class Tuple {
public:
    char field_0[8];
    unsigned long opcode;
    unsigned char kind;
    char field_d[3];
    TupleType type;
    char field_14[0x14];
    tagSYM *reg;
    char field_2c[4];
    Tuple *src;
    Tuple *dst;

    static void SetKind(Tuple *t, unsigned char kind);
    static Tuple *ChangeLeafType(Tuple *t, TupleType type);
    static void ChangeMbOpToOp(Tuple *t, unsigned long op);
};
unsigned long __fastcall MapOpcode(unsigned long op);

// @ 0x10044e00 open 92% frame: the original unset align arg is pushed straight from ecx with an extra 4-byte frame slot; ours reads it from the stack slot shared with init; block order of the checks follows the profile
void Tuple::ChangeMbOpToOp(Tuple *t, unsigned long op)
{
    SetKind(t, 0xc);
    t->opcode = MapOpcode(op);
    TyFEAlign align;                    // the original passes an unset value here
    TupleType init;
    init.Init(TY_I1, t->type.bits & 0xfff, align);
    TupleType ty = init;
    t->type = ty;
    if (t->src->kind != 1 || !t->src->reg || t->src->reg->field_8 != 1)
        ChangeLeafType(t->src, ty);
    if (t->dst->kind != 1 || !t->dst->reg || t->dst->reg->field_8 != 1)
        ChangeLeafType(t->dst, ty);
}
