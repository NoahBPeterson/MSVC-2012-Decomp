// Stores the two 64-bit halves of an integer vector to separate addresses.
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned Size() const { return bits & 0xfff; }
    static bool EquivType(const TupleType &a, const TupleType &b);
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
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
};
extern const TupleType g_103fa87c;
static __forceinline void Check(const TupleType &t) { __assume(t.bits != 0); }
static __forceinline bool Set(TupleType &t, const TupleType &f) { t.bits = f.bits; return true; }
struct Pair { TupleType type; TupleType other; };
// @ 0x10178ca0 forced conv ?MakeTmpIntrinsic@Tuple@@SIPAV1@GVTupleType@@PAV1@P6IX11@Z1@Z dead=3; frame align pad
void VECT_CgMdStoreNoncontiguous_i64xN(Tuple *t, Tuple **bases, Tuple *where, int)
{
    TupleType type = t->type;
    __assume(TupleType::EquivType(type, type));
    TupleType scalar = bases[0]->type;
    Tuple *count = Tuple::MakeIntConst(g_103fa87c, 8);
    for (int i = 0; i < 2; i++) {
        if (i) {
            Tuple *value = Tuple::MakeTmpUnary(0x50d, type, t, Tuple::InsertBefore, where);
            Tuple *shift = Tuple::MakeTmpUnary(0x50d, g_103fa87c, count, Tuple::InsertBefore, where);
            Tuple::MakeIntrinsic(0x2e6, type, t, value->dst, shift->dst, Tuple::InsertBefore, where);
        }
        Tuple *value = Tuple::MakeTmpUnary(0x50d, type, t, Tuple::InsertBefore, where);
        Tuple *half = Tuple::MakeTmpIntrinsic(0x75b, scalar, value->dst, Tuple::InsertBefore, where);
        Tuple::MakeUnary(0x510, scalar, bases[i], half->dst, Tuple::InsertBefore, where);
    }
}
