// Lowers a switch: a switch on the value, then one numbered branch per target.
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
enum TyBaseType { TYBT_NONE };
enum TyFEAlign { TYFEA_NONE };
class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    unsigned bits;
    TupleType() {}
    TupleType(unsigned base, unsigned short size) { Init((TyBaseType)base, size, TYFEA_NONE); }
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    unsigned Base() const { return bits >> 12 & 0x1f; }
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
    union { Tuple *prev; unsigned long token; };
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
    static Tuple *MakeUnaryNoDst(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
};
struct tagFUNC;
struct tagLABELOFFSETLIST;
extern TupleType g_103fa180;
extern TupleType g_103fa184;
Tuple *MSILLoweredBranch(unsigned long, Tuple *, Tuple *, unsigned, tagLABELOFFSETLIST *);
// @ 0x101ff400 exact
Tuple *MSILLoweredSwitch(Tuple *targets, Tuple *where, tagFUNC *func, unsigned offset, tagLABELOFFSETLIST *labels)
{
    int n = 0;
    for (Tuple *t = targets; t; t = t->next)
        n++;
    Tuple *sw = Tuple::MakeUnaryNoDst(0x66e, g_103fa180, Tuple::MakeIntConst(g_103fa184, n), Tuple::InsertBefore, where);
    while (n > 0) {
        Tuple *target = targets;
        targets = targets->next;
        Tuple *branch = MSILLoweredBranch(0x66f, target, where, offset, labels);
        Tuple::AppendSrc(branch, Tuple::MakeIntConst(g_103fa184, n));
        n--;
    }
    return sw;
}
