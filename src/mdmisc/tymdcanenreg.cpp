// Says whether a value of the given floating-point type can live in a register.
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
struct TLSSTATE {
    char field_0[0x123f4];
    int field_123f4;
};
extern __declspec(thread) TLSSTATE tls_0;
static __forceinline unsigned short SizeOf(TupleType type)
{
    return (unsigned short)type.bits & 0xfff;
}
static __forceinline bool IsPow2(unsigned x)
{
    return (x & (x - 1)) == 0;
}
// @ 0x100e0170 forced 0,1,7,8,2,3,4,5,6; prio s14 first
unsigned char TyMdCanEnReg(TupleType type)
{
    unsigned base = type.bits >> 12 & 0x1f;
    if ((base == 6 || base == 7) && SizeOf(type) && SizeOf(type) <= 8 && IsPow2(type.bits & 0xfff) && !tls_0.field_123f4)
        return 1;
    return 0;
}
