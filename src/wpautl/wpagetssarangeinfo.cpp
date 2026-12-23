// Narrows a range by what is known of a value through the definitions that give it.
struct tagSYM;
struct tagSYMBOL;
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
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
};
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagSYM {
    TupleType type;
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
struct s_realt;
struct tagWPACONSTINFO {
    unsigned char kind;             // 1 an integer, 2 a real, 3 and 4 a symbol
    char field_1[7];
    union {
        __int64 integer;
        s_realt *real;
        tagSYMBOL *symbol;
    };
};
struct tagWPARANGEDESC {
    tagWPARANGEDESC *next;
    int field_4;
    tagWPACONSTINFO low, high;
    unsigned char flags;
    unsigned char positive : 1;
    unsigned char negative : 1;
    char field_2a[6];
};
struct tagWPARANGEPARAMINFO {
    unsigned char param;
    char field_1[3];
    tagWPARANGEDESC *ranges;
};
extern const unsigned long RegAttrib[];
static __forceinline bool IsFixedReg(Tuple *leaf)
{
    tagSYM *reg = leaf->reg;
    return reg && reg->kind == 1 && (RegAttrib[reg->number] & 4);
}
static __forceinline unsigned DefNumber(Tuple *t) { return (unsigned)t->field_14 >> 2; }
static __forceinline bool Precedes(Tuple *from, unsigned number, TupleType type)
{
    return DefNumber(from) < number && type.bits == from->type.bits;
}
void WpaCheckRangesForConst(tagWPACONSTINFO, tagWPARANGEDESC *);
void WpaCheckRangesInRange(tagWPARANGEDESC *, tagWPARANGEDESC *);
int WpaRangeCanSkipConvert(Tuple *);
// @ 0x1012dad0 forced 0,1,2,3,4,8,9,10,11,12,13,14,15,16,28,40,41,5,6,17,18,19,20,21,23,24,25,26,27,29,34,35,30,31,32,33,36,39,38,37/7,22
int WpaGetSSARangeInfo(Tuple *leaf, tagWPARANGEDESC *range, tagWPACONSTINFO *constants, tagWPARANGEDESC **ranges)
{
    int known = 1;
    if (leaf->kind == 2 && leaf->sym->owner->field_10)
        return 0;
    if (!(1 << leaf->kind & 0x66) || (leaf->kind == 1 && IsFixedReg(leaf)) || !range)
        return 0;
    unsigned number = DefNumber(leaf);
    if (!number)
        return 0;
    if (constants[number].kind == range->low.kind) {
        WpaCheckRangesForConst(constants[number], range);
        return known;
    }
    if (ranges[number]) {
        WpaCheckRangesInRange(ranges[number], range);
        return known;
    }
    Tuple *def = leaf->prev;
    switch (def->opcode) {
    case 0x514:
        if (!WpaRangeCanSkipConvert(def))
            return 0;
    case 0x50d:
    case 0x510:
    case 0x517: {
        Tuple *src = def->src;
        if (!(1 << src->kind & 0x66) || (src->kind == 1 && IsFixedReg(src)))
            return 0;
        Tuple *from = src->prev;
        if (!from || !DefNumber(from))
            return 0;
        if (!Precedes(from, number, src->type))
            return 0;
        return WpaGetSSARangeInfo(from, range, constants, ranges);
    }
    case 0x529:
        for (Tuple *src = def->src; src; src = src->next) {
            if (!known || !src->prev || DefNumber(src->prev) >= number) {
                known = 0;
                break;
            }
            known &= WpaGetSSARangeInfo(src->prev, range, constants, ranges);
        }
        return known;
    }
    return 0;
}
