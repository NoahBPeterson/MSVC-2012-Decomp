// Stores the two doubles of a vector to separate addresses.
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
    static Tuple *MakeIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeSymSet(unsigned);
};
unsigned ItfNewPAS(unsigned, long, unsigned);
static __forceinline void Check(const TupleType &t) { __assume(t.bits != 0); }
static __forceinline bool Set(TupleType &t, const TupleType &f) { t.bits = f.bits; return true; }
struct Pair { TupleType type; TupleType other; };
// @ 0x10177dd0 forced frame align pad
void VECT_CgMdStoreNoncontiguous_f64x2(Tuple *t, Tuple **bases, Tuple *where)
{
    TupleType type = t->type;
    __assume(TupleType::EquivType(type, type));
    TupleType scalar = bases[0]->src->type;
    Tuple *memory = Tuple::MakeSymSet(ItfNewPAS(bases[0]->field_28, 0, type.Size()));
    Tuple *address = Tuple::MakeTmpUnary(0x50d, scalar, bases[0]->src, Tuple::InsertBefore, where);
    Tuple *value = Tuple::MakeTmpUnary(0x50d, type, t, Tuple::InsertBefore, where);
    value->src->type = type;
    Tuple::MakeIntrinsic(0x2b7, type, memory, address->dst, value->dst, Tuple::InsertBefore, where);
    address = Tuple::MakeTmpUnary(0x50d, scalar, bases[1]->src, Tuple::InsertBefore, where);
    value = Tuple::MakeTmpUnary(0x50d, type, t, Tuple::InsertBefore, where);
    value->src->type = type;
    Tuple::MakeIntrinsic(0x2b6, type, memory, address->dst, value->dst, Tuple::InsertBefore, where);
}
