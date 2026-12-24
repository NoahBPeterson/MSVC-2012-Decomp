// Expands a string length intrinsic: a loop looks for the end of the string, the length is the distance it went.
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    int IsCompatibleWith(TupleType other) const;
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition : 5;
    TupleType type;
    unsigned ssaState : 2;
    unsigned ssaNumber : 30;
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
    static void Free(Tuple *);
    static Tuple *UnlinkDst(Tuple *, Tuple *);
    static Tuple *UnlinkSrc(Tuple *, Tuple *);
    static void Unlink(Tuple *);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
    static Tuple *MakeTmpCompare(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static void ChangeSDSUtoSDMU(Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
};
#pragma pack(push, 1)
struct tagSYMLINK {
    char field_0[0x10];
    int field_10;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;             // 0x08
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYMLINK *owner;              // 0x0c
    int field_10;
    int field_14;
    Tuple *def;                     // 0x18
    int field_1c;
    int number;                     // 0x20
    char field_24[0x13];
    tagSYMBOL *symbol;              // 0x37
    char field_3b[9];
    unsigned char flags_44;         // 0x44
};
#pragma pack(pop)
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
struct tagFUNC;
unsigned long MapOpcode(unsigned long opcode);
tagSYMBOL *funcnewlabel(tagFUNC *func);
extern TupleType g_103e8168, g_103e8174, g_103e8178;
// @ 0x101d6780 open 86% regalloc: whole body; the original computes the kind mask twice where ours keeps it in edx, picks the last opcode with a branch where ours uses setne, and keeps the pointer and the types in other registers and slots (Free's argument is dropped by the link: conv ?Free@Tuple@@SIXPAV1@@Z dead=0)
Tuple *MscStringLen(tagFUNC *func, Tuple *t)
{
    TupleType charType;
    int unit;
    unsigned short number = t->intrinNum;
    if (number != 0xa7) {
        charType = g_103e8174;
        unit = 2;
    } else {
        charType = g_103e8178;
        unit = 1;
    }
    Tuple *def = t->src->sym->def;
    Tuple *string = def->src;
    if (!(In(string->kind, 6) && string->sym->def) && In(string->kind, 6)) {
        Tuple::UnlinkSrc(def, string);
        Tuple::Unlink(def);
        Tuple::Free(def);
    } else {
        def->opcode = MapOpcode(0x510);
        Tuple::ChangeSDSUtoSDMU(def);
        string = def->dst;
    }
    TupleType stringType = string->type;
    Tuple *dst = t->dst;
    TupleType resultType = dst->type;
    Tuple::UnlinkDst(t, dst);
    Tuple *end = Tuple::MakeLabel(funcnewlabel(func));
    Tuple *pointer = Tuple::MakeTmpVar(string->type);
    Tuple *last = Tuple::MakeUnary(0x510, string->type, pointer, string, Tuple::InsertBefore, t);
    Tuple *scan = Tuple::MakeLabel(funcnewlabel(func));
    Tuple::InsertAfter(last, scan);
    Tuple *character = Tuple::MakeIndir(0x4fe, charType, 0, 0, pointer, 0, 0, 1);
    Tuple *compare = Tuple::MakeTmpCompare(0x53d, charType, character, Tuple::MakeIntConst(charType, 0), Tuple::InsertAfter, scan);
    last = Tuple::MakeBranch(0x546, 1, end, compare->dst, compare, Tuple::InsertAfter, compare);
    Tuple *one = Tuple::MakeIntConst(pointer->type, unit);
    last = Tuple::MakeBinary(0x52c, pointer->type, pointer, pointer, one, Tuple::InsertAfter, last);
    last = Tuple::MakeBranch(0x547, 0, scan, 0, 0, Tuple::InsertAfter, last);
    Tuple::InsertAfter(last, end);
    last = Tuple::MakeTmpBinary(0x52d, stringType, pointer, string, Tuple::InsertAfter, end);
    Tuple *length = last->dst;
    switch (unit) {
    case 2:
        last = Tuple::MakeTmpBinary(0x537, stringType, length, Tuple::MakeIntConst(g_103e8168, 1), Tuple::InsertAfter, last);
        length = last->dst;
        break;
    }
    int compatible = resultType.IsCompatibleWith(stringType);
    last = Tuple::MakeUnary(compatible ? 0x514 : 0x510, resultType, dst, length, Tuple::InsertAfter, last);
    Tuple::Unlink(t);
    Tuple::Free(t);
    return last;
}
