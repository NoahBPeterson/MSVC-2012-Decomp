// The bits that a shift by a constant leaves of its operand.
enum TyBaseType {};
enum TyFEAlign {};
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    TupleType(const TupleType &other) : bits(other.bits) {}
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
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
    static __int64 FixIval(__int64, TupleType);
};
struct SizeWord { unsigned short size : 12; };
static __forceinline unsigned short SizeOf(const TupleType &type) { return ((SizeWord *)&type)->size; }
struct IntLeaf {
    char field_0[0x28];
    __int64 value;
};
// @ 0x1016fe40 forced 0,2,3,4,5,6,1; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3
__int64 OptAndMask(Tuple *t)
{
    __int64 count = ((IntLeaf *)t->src->next)->value;
    if (t->opcode == 0x530)
        return (unsigned __int64)Tuple::FixIval(-1, TupleType((TyBaseType)2, SizeOf(t->type), (TyFEAlign)0)) >> (int)count;
    __int64 mask = Tuple::FixIval((__int64)-1 << (int)count, t->type);
    if (t->opcode == 0x537 && (t->type.bits & 0x1f000) == 0x1000)
        mask |= Tuple::FixIval((__int64)1 << (SizeOf(t->type) * 8 - 1), t->type);
    return mask;
}
