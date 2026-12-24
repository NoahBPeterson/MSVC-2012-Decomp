// Lengthening immediates, SSA peepholes.
enum TyBaseType { TY_NONE };
enum TyFEAlign { ALIGN_NONE };
class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
    TyBaseType BaseType() const { return (TyBaseType)((bits >> 12) & 31); }
    TupleType(TyBaseType base, unsigned short width) { Init(base, width, ALIGN_NONE); }
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    tagSYM *sym;
    char field_10[0x28];
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
};

#pragma pack(push, 4)
class Tuple {
public:
    char field_0[0xc];
    unsigned char kind;
    char field_d[3];
    TupleType type;
    char field_14[0x10];
    tagSYM *sym;
    union { tagSYM *reg; __int64 ival; };
    Tuple *src;
    Tuple *dst;
    static __int64 FixIval(__int64, TupleType);
};
#pragma pack(pop)

tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);

// @ 0x101a26d0 forced 0,1,5,2,3,4; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; reg t#1 ecx
void __fastcall PpLengthenImmeds(Tuple *t)
{
    Tuple *dst = t->dst;
    if (dst->kind != 1 || dst->reg)
        return;
    tagSYM *old = dst->sym;
    if (old->kind != 3 || old->sym != old)
        return;
    const TupleType wide(t->type.BaseType(), 4);
    // Copy the constructed value so its bits stay in a register across SymMakeEquiv.
    TupleType type(wide);
    t->type = type;
    dst->type = type;
    tagSYM *newsym = SymMakeEquiv(old, type, 4, 0);
    dst->sym = newsym;
    Tuple *src = t->src;
    src->type = type;
    src->ival = Tuple::FixIval(src->ival, type);
    newsym->field_38 = old->field_38;
    newsym->field_3c = old->field_3c;
    newsym->field_40 = old->field_40;
    newsym->field_44 = old->field_44;
}
