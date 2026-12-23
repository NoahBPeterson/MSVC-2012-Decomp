// Replaces the carry flag a rotate writes by a fresh physical register when the flags are not live.
struct tagSYM;
struct tagBLOCK;
union tagYMMVALTYPE { unsigned words[8]; };
enum TyBaseType { TY_NONE };
enum TyFEAlign { TY_ALIGN };
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return bits & 0xfff; }
    TupleType(TyBaseType base, unsigned short size) { Init(base, size, TY_ALIGN); }
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char field_f;
    TupleType type;
    unsigned field_14;
    Tuple *def;
    unsigned field_1c;
    int field_20;
    tagSYM *sym;
    union {
        tagSYM *reg;
        __int64 value;
        struct { int field_28; tagBLOCK *blk; };
        struct { int low; int high; };
    };
    Tuple *src;
    Tuple *dst;
    static Tuple *MakePhysReg(unsigned long, TupleType);
    void set_ssa_DefNo(unsigned);
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    unsigned number;
};
struct SsaUse {
    tagSYM *sym;
    Tuple *use;
};
struct SsaDefUses {
    unsigned count;
    unsigned capacity;
    SsaUse *list;
};
extern __declspec(thread) SsaDefUses *tls_114cc;
int PpCcLiveAtTuple(Tuple *);
void PpSsaTupReplaceSpecificDst(Tuple *, Tuple *, Tuple *);
extern TupleType g_103fa2d8;
// @ 0x1019e180 forced 0,1,2,3,4,10,11,5,6,7,9,8; reg _t$1 ebx
int PpSsaExtendRotateCFlags(Tuple *t, Tuple **out)
{
    Tuple *flags = t->dst->next;
    if (!flags || flags->kind != 1 || !flags->reg || flags->reg->kind != 1 || flags->reg->number != 0x16a)
        return 0;
    if (PpCcLiveAtTuple(t))
        return 0;
    Tuple *reg = Tuple::MakePhysReg(0x161, g_103fa2d8);
    reg->field_14 = reg->field_14 & ~1 | 2;
    reg->set_ssa_DefNo(flags->field_14 >> 2);
    if ((1 << reg->kind & 6) && reg->sym->field_18)
        reg->sym = flags->sym;
    PpSsaTupReplaceSpecificDst(t, flags, reg);
    *out = t;
    return 1;
}
