// Gives the type an intrinsic writes through its destination.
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
};
extern TupleType g_103e79a0;
extern TupleType g_103e79a4;
extern TupleType g_103e79b0;
// @ 0x101c8690 forced 0,1,2,3,4,5,6,8,7,9,10
TupleType IntrinsicWriteType(Tuple *t)
{
    switch (t->intrinNum) {
    case 0x2b1:
    case 0x2b6:
    case 0x2b7:
    case 0x31c:
        return g_103e79a4;
    case 0x748:
        return g_103e79a0;
    }
    if ((unsigned short)t->type.bits & 0xfff)
        return t->type;
    return g_103e79b0;
}
