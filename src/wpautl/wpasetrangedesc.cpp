// Fills in a range descriptor from the constants or the symbol at its ends, and makes it when there is none.
enum tagMEMPOOL { POOL_0 };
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
};
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    Tuple *last;
};
struct IntLeaf {
    char field_0[0x28];
    __int64 value;
};
static __forceinline bool IsKind(unsigned char kind, int wanted) { return kind == wanted; }
char *getmem(unsigned pool, unsigned size);
#pragma pack(push, 4)
struct s_realt {
    double value;
    int precision;
};
struct RealLeaf {
    char field_0[0x24];
    s_realt real;
};
#pragma pack(pop)
struct tagWPACONSTINFO {
    unsigned char kind;
    char field_1[7];
    union {
        __int64 integer;
        s_realt *real;
        int symbol;
    };
};
struct tagWPARANGEDESC {
    tagWPARANGEDESC *next;
    int field_4;
    tagWPACONSTINFO low, high;
    unsigned char flags;
    unsigned char field_29;
    char field_2a[6];
};
static __forceinline s_realt *CopyReal(Tuple *leaf)
{
    s_realt *real = (s_realt *)getmem(5, sizeof(s_realt));
    *real = ((RealLeaf *)leaf)->real;
    return real;
}
// @ 0x1012da20 forced 0,1,2,3,11,4,5/6,7,8,9,10; shrinkwrap off
tagWPARANGEDESC *WpaSetRangeDesc(tagWPARANGEDESC *range, Tuple *low, Tuple *high, unsigned char flags, Tuple *leaf, tagMEMPOOL pool)
{
    if (!range)
        range = (tagWPARANGEDESC *)getmem(pool, sizeof(tagWPARANGEDESC));
    range->flags = flags;
    range->field_29 |= 3;
    unsigned base = leaf->type.bits >> 12 & 0x1f;
    if (1 << base & 0x1e) {
        range->low.kind = 1;
        range->high.kind = 1;
        range->low.integer = ((IntLeaf *)low)->value;
        range->high.integer = ((IntLeaf *)high)->value;
    } else if (base == 5) {
        range->low.kind = 2;
        range->high.kind = 2;
        range->low.real = CopyReal(low);
        range->high.real = CopyReal(high);
    } else if (IsKind(leaf->kind, 4)) {
        range->low.kind = 3;
        range->low.symbol = leaf->sym->owner->field_4;
    } else if (IsKind(leaf->kind, 3)) {
        range->low.kind = 4;
        range->low.symbol = leaf->sym->owner->field_4;
    }
    return range;
}
