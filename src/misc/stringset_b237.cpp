// Expands a string fill intrinsic (_strset, _wcsset): a loop that stores the value until it finds the terminator.
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
enum tagMEMPOOL { MPOOL_0 };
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
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *UseLeaf(Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *MakeUnaryNoDst(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *ChangeLeafType(Tuple *, TupleType);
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
struct tagFUNC;
unsigned long MapOpcode(unsigned long opcode);
tagSYMBOL *funcnewlabel(tagFUNC *func);
extern TupleType g_103e8174, g_103e8178;

struct ThreadState {
    char field_0[0x123ec];
    int field_123ec;                                // the thread's 0x123f4
};
extern __declspec(thread) char tls_8[];

enum { OP_ASSIGN = 0x510, OP_WIDEN = 0x514, OP_ADD = 0x52c, OP_COMPARE = 0x53d, OP_CBRANCH = 0x546, OP_GOTO = 0x547 };

// @ 0x101d69f0 forced frame align pad; conv ?Free@Tuple@@SIXPAV1@@Z dead=0; reg t567 edx; reg t568 ecx; reg s675 ecx; reg _t$1#2 ebx
Tuple *MscStringSet(tagFUNC *func, Tuple *t, int wide)
{
    TupleType charType;
    int unit;
    if (wide) {
        charType = g_103e8174;
        unit = 2;
    } else {
        charType = g_103e8178;
        unit = 1;
    }
    Tuple *string = t->src;
    Tuple *fill = string->next;
    Tuple *def = string->sym->def;
    def->opcode = MapOpcode(OP_ASSIGN);
    Tuple::ChangeSDSUtoSDMU(def);
    def = fill->sym->def;
    def->opcode = MapOpcode(OP_ASSIGN);
    Tuple *instr = Tuple::MakeUnaryNoDst(OP_ASSIGN, t->type, string, Tuple::InsertBefore, t);
    Tuple *result = t->dst;
    instr->dst = result;
    t->dst = 0;
    instr = Tuple::MakeUnaryNoDst(OP_ASSIGN, charType, fill, Tuple::InsertBefore, t);
    Tuple *value = Tuple::MakeTmpVar(charType);
    instr->dst = Tuple::UseLeaf(value);
    ThreadState *state = (ThreadState *)tls_8;
    __assume(state != 0);
    if (state->field_123ec)
        Tuple::ReplaceSrc(instr, instr->src, Tuple::MakeTmpUnary(OP_WIDEN, charType, instr->src, Tuple::InsertBefore, instr)->dst);
    else
        Tuple::ChangeLeafType(instr->src, charType);
    Tuple *end = Tuple::MakeLabel(funcnewlabel(func));
    Tuple *loop = Tuple::MakeLabel(funcnewlabel(func));
    Tuple::InsertBefore(t, loop);
    Tuple *compare = Tuple::MakeTmpCompare(OP_COMPARE, charType, Tuple::MakeIndir(0x4fe, charType, 0, 0, string, 0, 0, 0xff),
                                           Tuple::MakeIntConst(charType, 0), Tuple::InsertBefore, t);
    Tuple::MakeBranch(OP_CBRANCH, 1, end, compare->dst, compare, Tuple::InsertBefore, t);
    Tuple::MakeUnary(OP_ASSIGN, charType, Tuple::MakeIndir(0x4fe, charType, 0, 0, string, 0, 0, 0xff), value, Tuple::InsertBefore, t);
    Tuple *sum = Tuple::MakeTmpBinary(OP_ADD, string->type, string, Tuple::MakeIntConst(string->type, unit), Tuple::InsertBefore, t);
    Tuple::MakeUnary(OP_ASSIGN, string->type, string, sum->dst, Tuple::InsertBefore, t);
    Tuple::MakeBranch(OP_GOTO, 0, loop, 0, 0, Tuple::InsertBefore, t);
    Tuple::InsertBefore(t, end);
    result = Tuple::Copy(result, MPOOL_0);
    Tuple::InsertBefore(t, result);
    Tuple::Unlink(t);
    Tuple::Free(t);
    return result;
}
