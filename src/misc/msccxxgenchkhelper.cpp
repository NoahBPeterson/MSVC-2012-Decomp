// Builds the null check around a C++ pointer conversion and gives the branch that skips it.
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
    static Tuple *MakeTmpCompare(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
};
struct tagFUNC;
tagSYMBOL *funcnewlabel(tagFUNC *);
// @ 0x1008b990 forced 0,1,3/2
Tuple *MscCxxGenChkHelper(tagFUNC *func, Tuple *src, Tuple *dst, int notNull, Tuple *where)
{
    Tuple *result;
    Tuple *skip = Tuple::MakeLabel(funcnewlabel(func));
    Tuple *done = Tuple::MakeLabel(funcnewlabel(func));
    Tuple *cmp = Tuple::MakeTmpCompare(0x53d, src->type, src, Tuple::MakeIntConst(src->type, 0), Tuple::InsertBefore, where);
    if (notNull) {
        Tuple::MakeBranch(0x546, 1, skip, cmp->dst, cmp, Tuple::InsertBefore, where);
        result = Tuple::MakeBranch(0x547, 0, done, 0, 0, Tuple::InsertBefore, where);
        Tuple::InsertBefore(where, skip);
        Tuple::MakeUnary(0x510, dst->type, dst, Tuple::MakeIntConst(dst->type, 0), Tuple::InsertBefore, where);
    } else {
        Tuple::MakeBranch(0x546, 2, skip, cmp->dst, cmp, Tuple::InsertBefore, where);
        Tuple::MakeUnary(0x510, dst->type, dst, Tuple::MakeIntConst(dst->type, 0), Tuple::InsertBefore, where);
        Tuple::MakeBranch(0x547, 0, done, 0, 0, Tuple::InsertBefore, where);
        Tuple::InsertBefore(where, skip);
        result = done;
    }
    Tuple::InsertBefore(where, done);
    return result;
}
