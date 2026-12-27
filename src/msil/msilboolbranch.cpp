// build: /Zc:wchar_t-
// Lowers a branch on a value being true or false: compare with zero, then branch to the target label.
struct tagSYM;
struct tagSYMBOL;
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
    union { int field_3c; tagSYMBOL *callee; };
    unsigned char field_40;
    unsigned char flags41;
    unsigned short field_42;
    int field_44;
    unsigned short intrinNum;
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpCompare(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static void Free(Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
};
struct tagLABELOFFSETLIST;
struct tag_TARGETFIXUPLIST;
__declspec(noreturn) void assert(const unsigned short *, int);
Tuple *MSILHandleNonEmptyStack(Tuple *, unsigned, tag_TARGETFIXUPLIST **, Tuple *);
Tuple *MSILGetTargetLabel(tagLABELOFFSETLIST *, unsigned);
Tuple *MSILCopyStack(Tuple *);
// @ 0x101fa220 forced frame align pad
Tuple *MSILBoolBranch(Tuple *cond, unsigned char op, Tuple *target, Tuple *where, unsigned offset, tagLABELOFFSETLIST *labels, tag_TARGETFIXUPLIST **fixups)
{
    Tuple *stack = cond->prev;
    TupleType type = cond->type;
    if (stack) {
        if (target->field_28 < 0)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\msil.c", 0x996);
        stack = MSILHandleNonEmptyStack(stack, target->field_28 + offset, fixups, where);
    }
    Tuple *cmp = Tuple::MakeTmpCompare(0x53d, type, cond, Tuple::MakeIntConst(type, 0), Tuple::InsertBefore, where);
    int delta = target->field_28;
    Tuple::Free(target);
    Tuple *label = MSILGetTargetLabel(labels, delta + offset);
    Tuple::MakeBranch(0x546, op, label, cmp->dst, cmp, Tuple::InsertBefore, where);
    return MSILCopyStack(stack);
}
