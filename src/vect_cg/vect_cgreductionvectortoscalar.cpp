// Reduces a vector to a scalar: adds the partial sums if there are two, then extracts the first element before the given tuple.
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
    static void Unlink(Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned short, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *ReplaceAndUnlinkSrc(Tuple *, Tuple *, Tuple *);
};
enum ISA_AVAILABILITY { ISA_NONE };
class VectorOpcodeTable {
public:
    unsigned short match(unsigned long opcode, TupleType type, int width, ISA_AVAILABILITY isa) const;
};
extern const VectorOpcodeTable vectorOpcodeTable;
// @ 0x10176d60 forced conv ?match@VectorOpcodeTable@@QBEGKVTupleType@@HW4ISA_AVAILABILITY@@@Z dead=0,4; conv ?MakeTmpIntrinsic@Tuple@@SIPAV1@GVTupleType@@PAV1@P6IX11@Z1@Z dead=3; frame align pad
void VECT_CgReductionVectorToScalar(Tuple *t, Tuple *before, Tuple *vector, Tuple *other, int width, ISA_AVAILABILITY isa)
{
    TupleType type = vector->type;
    TupleType scalarType = t->type;
    if (other) {
        unsigned short number = vectorOpcodeTable.match(0x52c, scalarType, width, isa);
        Tuple *left = Tuple::MakeTmpUnary(0x50d, type, vector, Tuple::InsertBefore, before);
        Tuple *right = Tuple::MakeTmpUnary(0x50d, type, other->dst, Tuple::InsertBefore, before);
        Tuple::MakeIntrinsic(number, type, vector, left->dst, right->dst, Tuple::InsertBefore, before);
    }
    Tuple *copy = Tuple::MakeTmpUnary(0x50d, type, vector, Tuple::InsertBefore, before);
    Tuple *scalar = Tuple::MakeTmpIntrinsic(0xc09, scalarType, copy->dst, Tuple::InsertBefore, before);
    Tuple::ReplaceAndUnlinkSrc(t, t->src, scalar->dst);
    Tuple::Unlink(t);
    Tuple::InsertBefore(before, t);
}
