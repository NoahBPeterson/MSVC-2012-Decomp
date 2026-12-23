// Whether a loop with this instruction may still be unrolled.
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
    unsigned short line;
    unsigned short field_22;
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
    static unsigned char QuerySideEffectHelper(Tuple *, unsigned char);
};
struct tagLOOP;
static __forceinline bool IsOneOf(unsigned short number)
{
    unsigned short last = 0xe6;
    __assume(number != 0);
    return number == 0xf || number == 0x5d || number == last;
}
static __forceinline bool IsAllowedIntrinsic(unsigned short number)
{
    return number == 0x11 || number == 0x10 || number == 0x9f || number == 0xa0 || number == 0xa1 || number == 0xa2 ||
           number == 0x5f7 || number == 0x5f8 || number == 0x5f5 || number == 0x5f6 || number == 0x32d ||
           number == 0x32e || IsOneOf(number);
}
// @ 0x100881c0 forced 0,3,4,5,7,8,24,26,27,2,25~,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,28,29,1/6; copyprop L6#58 off
int LurAdmissibleTuple(tagLOOP *, Tuple *t)
{
    if (t->opcode == 0x553 && t->intrinNum == 0x20b)
        return 1;
    if (t->kind == 0xe || t->kind == 0x13 || (t->kind == 0x15 && t->opcode == 0x555) || t->opcode == 0x51b)
        return 0;
    if (t->opcode == 0x553 && !IsAllowedIntrinsic(t->intrinNum))
        return 0;
    if (Tuple::QuerySideEffectHelper(t, 1) && t->kind != 0x11)
        return 0;
    if (t->kind == 0xf || t->kind == 0x17)
        return 0;
    return 1;
}
