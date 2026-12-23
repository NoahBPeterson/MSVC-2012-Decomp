// Picks the move opcode between operands of the given types, a widening XMM move when an integer and a float of 4 or 8 bytes meet.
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
static __forceinline unsigned short SizeOf(Tuple *t)
{
    return *(unsigned short *)&t->type.bits & 0xfff;
}
// @ 0x1013e8a0 forced 0,1,11/2,3,4,5,6,7,8,9,10
unsigned long MdmFixMovOpcode(Tuple *t, Tuple *dst, Tuple *src)
{
    if (t->opcode != 0x13b)
        return 0x4f6;
    if (((src->type.bits & 0x1f000) == 0x5000) != ((dst->type.bits & 0x1f000) == 0x5000)) {
        if (SizeOf(src) >= SizeOf(dst) && (SizeOf(src) == 4 || SizeOf(src) == 8) && (SizeOf(dst) == 4 || SizeOf(dst) == 8))
            return 0x13e;
    }
    return 0x4f6;
}
