// Expands the string and memory compare intrinsics into a loop over the elements; the result is -1, 0 or 1.
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(unsigned value) : bits(value) {}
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
    static void Unlink(Tuple *);
    static void Remove(Tuple *, int);
    static void RemoveSrc(Tuple *, Tuple *);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
    static Tuple *MakeTmpCompare(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeLabel(tagSYMBOL *);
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
extern TupleType g_103e8174, g_103e8178, g_103e817c;

// Assertions in the accessors are assumptions here; they keep the compiler from merging or folding the reads.
static __forceinline Tuple *DefOf(tagSYM *sym) { __assume(sym != 0); return sym->def; }
static __forceinline unsigned short IntrinOf(Tuple *t) { __assume(t != 0); return t->intrinNum; }

enum { INTRIN_STRCMP = 0xa5, INTRIN_MEMCMP = 0xaa };
enum { OP_ASSIGN = 0x510, OP_ADD = 0x52c, OP_SUB = 0x52d, OP_COMPARE = 0x53d, OP_CBRANCH = 0x546, OP_GOTO = 0x547 };

// @ 0x101d5980 forced frame align pad; conv ?Free@Tuple@@SIXPAV1@@Z dead=0; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg t1155 eax; reg t1156 eax; prio t1219 last; reg s1406 esi; reg s1407 esi; reg s1405 ecx; reg s1410 ecx; reg s1411 ecx; reg _pointerType$1#2 eax; reg _pointerType$1#5 ecx
Tuple *MscCompare(tagFUNC *func, Tuple *t)
{
    TupleType charType;
    int unit;
    Tuple *count;
    Tuple *def;
    switch (t->intrinNum) {
    case INTRIN_STRCMP:
        charType = g_103e8178;
        unit = 1;
        break;
    case INTRIN_MEMCMP: {
        def = t->src->next->next->sym->def;
        def->opcode = MapOpcode(OP_ASSIGN);
        Tuple::ChangeSDSUtoSDMU(def);
        count = def->dst;
        Tuple *leaf = t->src->next->next->next;
        if (leaf && In(leaf->kind, 6) && DefOf(leaf->sym)) {
            Tuple::Remove(DefOf(leaf->sym), 0);
            Tuple *next = leaf->next;
            Tuple::RemoveSrc(t, leaf);
            if (next && In(next->kind, 6) && DefOf(next->sym)) {
                Tuple::Remove(DefOf(next->sym), 0);
                Tuple::RemoveSrc(t, next);
            }
        }
        charType = g_103e817c;
        unit = 1;
        break;
    }
    default:
        charType = g_103e8174;
        unit = 2;
        break;
    }
    def = t->src->sym->def;
    def->opcode = MapOpcode(OP_ASSIGN);
    Tuple::ChangeSDSUtoSDMU(def);
    Tuple *first = def->dst;
    def = t->src->next->sym->def;
    def->opcode = MapOpcode(OP_ASSIGN);
    Tuple::ChangeSDSUtoSDMU(def);
    Tuple *second = def->dst;
    unsigned pointerType = first->type.bits;        // as a TupleType it would be one of the first to get a register
    Tuple *step = Tuple::MakeIntConst(pointerType, unit);
    Tuple *dst = t->dst;
    TupleType resultType = dst->type;
    if (In(dst->kind, 6) && dst->sym->def)
        Tuple::ChangeSDSUtoSDMU(t);
    Tuple::UnlinkDst(t, dst);
    Tuple *end = Tuple::MakeLabel(funcnewlabel(func));
    Tuple::InsertBefore(t, end);
    Tuple::MakeUnary(OP_ASSIGN, resultType, dst, Tuple::MakeIntConst(resultType, 0), Tuple::InsertBefore, end);
    Tuple *compare;
    if (IntrinOf(t) == INTRIN_MEMCMP) {
        TupleType countType = count->type;
        compare = Tuple::MakeTmpCompare(OP_COMPARE, countType, count, Tuple::MakeIntConst(countType, 0), Tuple::InsertBefore, end);
        Tuple::MakeBranch(OP_CBRANCH, 1, end, compare->dst, compare, Tuple::InsertBefore, end);
    }
    Tuple *loop = Tuple::MakeLabel(funcnewlabel(func));
    Tuple::InsertBefore(end, loop);
    Tuple *element = Tuple::MakeIndir(0x4fe, charType, 0, 0, first, 0, 0, 1);
    Tuple *left = Tuple::MakeUnary(OP_ASSIGN, charType, Tuple::MakeTmpVar(charType), element, Tuple::InsertBefore, end)->dst;
    element = Tuple::MakeIndir(0x4fe, charType, 0, 0, second, 0, 0, 1);
    Tuple *right = Tuple::MakeUnary(OP_ASSIGN, charType, Tuple::MakeTmpVar(charType), element, Tuple::InsertBefore, end)->dst;
    Tuple *skip = Tuple::MakeLabel(funcnewlabel(func));
    compare = Tuple::MakeTmpCompare(OP_COMPARE, charType, left, right, Tuple::InsertBefore, end);
    Tuple::MakeBranch(OP_CBRANCH, 6, skip, compare->dst, compare, Tuple::InsertBefore, end);
    Tuple::MakeUnary(OP_ASSIGN, resultType, dst, Tuple::MakeIntConst(resultType, -1), Tuple::InsertBefore, end);
    Tuple::MakeBranch(OP_GOTO, 0, end, 0, 0, Tuple::InsertBefore, end);
    Tuple::InsertBefore(end, skip);
    skip = Tuple::MakeLabel(funcnewlabel(func));
    compare = Tuple::MakeTmpCompare(OP_COMPARE, charType, left, right, Tuple::InsertBefore, end);
    Tuple::MakeBranch(OP_CBRANCH, 5, skip, compare->dst, compare, Tuple::InsertBefore, end);
    Tuple::MakeUnary(OP_ASSIGN, resultType, dst, Tuple::MakeIntConst(resultType, 1), Tuple::InsertBefore, end);
    Tuple::MakeBranch(OP_GOTO, 0, end, 0, 0, Tuple::InsertBefore, end);
    Tuple::InsertBefore(end, skip);
    if (IntrinOf(t) == INTRIN_MEMCMP) {
        TupleType countType = count->type;
        Tuple *one = Tuple::MakeIntConst(countType, 1);
        compare = Tuple::MakeTmpCompare(OP_COMPARE, countType, count, one, Tuple::InsertBefore, end);
        Tuple::MakeBranch(OP_CBRANCH, 1, end, compare->dst, compare, Tuple::InsertBefore, end);
        Tuple::MakeBinary(OP_SUB, count->type, count, count, one, Tuple::InsertBefore, end);
        one = Tuple::MakeIntConst(pointerType, 1);
        Tuple::MakeBinary(OP_ADD, pointerType, first, first, one, Tuple::InsertBefore, end);
        Tuple::MakeBinary(OP_ADD, pointerType, second, second, one, Tuple::InsertBefore, end);
    } else {
        skip = Tuple::MakeLabel(funcnewlabel(func));
        compare = Tuple::MakeTmpCompare(OP_COMPARE, charType, left, Tuple::MakeIntConst(charType, 0), Tuple::InsertBefore, end);
        Tuple::MakeBranch(OP_CBRANCH, 1, end, compare->dst, compare, Tuple::InsertBefore, end);
        Tuple::MakeBinary(OP_ADD, pointerType, first, first, step, Tuple::InsertBefore, end);
        Tuple::MakeBinary(OP_ADD, pointerType, second, second, step, Tuple::InsertBefore, end);
    }
    Tuple::MakeBranch(OP_GOTO, 0, loop, 0, 0, Tuple::InsertBefore, end);
    Tuple::Unlink(t);
    Tuple::Free(t);
    return end;
}
