// Inserts a compare of an index against its limit and a branch to the range-check failure before a tuple.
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
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *Copy(Tuple *, enum tagMEMPOOL);
    static Tuple *MakeTmpCompare(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
};
struct tagFUNC;
enum tagMEMPOOL { POOL_0 };
extern TupleType g_103e79a4;
Tuple *BreakSDSU(Tuple *);
tagSYMBOL *newlabel();
Tuple *RangeCheckFailInstruction(Tuple *, Tuple *);
void HandlePogo(Tuple *);
// @ 0x101c7780 exact
int InsertRangeCheck(tagFUNC *fn, Tuple *t, Tuple *index, __int64 limit)
{
    Tuple *at = BreakSDSU(t);
    unsigned char kind = index->kind;
    if (kind != 0 && kind < 0x20) {
        Tuple *bound = Tuple::MakeIntConst(g_103e79a4, limit);
        Tuple *label = Tuple::MakeLabel(newlabel());
        Tuple::InsertBefore(at, label);
        Tuple *fail = RangeCheckFailInstruction(index, label);
        Tuple *cmp = Tuple::MakeTmpCompare(0x53d, g_103e79a4, Tuple::Copy(index, POOL_0), bound, Tuple::InsertBefore, fail);
        HandlePogo(Tuple::MakeBranch(0x546, 5, label, cmp->dst, cmp, Tuple::InsertAfter, cmp));
        return 1;
    }
    return 0;
}
