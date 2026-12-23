// Lowers ldobj: an intrinsic that loads a value type of the class's size, rounded up to four bytes.
enum tagMEMPOOL { MEMPOOL_DEFAULT };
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
    static Tuple *Copy(Tuple *, enum tagMEMPOOL);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, unsigned short, void (*)(Tuple *, Tuple *), Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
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
struct tagCILMETASCOPE;
#pragma pack(push, 1)
struct tagMETAINFO { char field_0[0x4d]; unsigned long token; };
#pragma pack(pop)
struct tagCLASSSYM { int field_0; tagMETAINFO *info; };
unsigned IMetaGetClassSize(tagCILMETASCOPE *, unsigned long, int *);
// @ 0x101feba0 forced conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; frame align pad; reg _info$1 eax
Tuple *MSILLoadObj(tagCILMETASCOPE *scope, Tuple *addr, Tuple *cls, Tuple *where)
{
    tagMETAINFO *info = ((tagCLASSSYM *)cls->sym)->info;
    Tuple *saved = addr->prev;
    unsigned size = IMetaGetClassSize(scope, info->token, 0) + 3 & ~3;
    TupleType type;
    type = TupleType(6, size);
    Tuple *tmp = Tuple::MakeTmpReg(type);
    Tuple *a = Tuple::MakeTmpUnary(0x50d, addr->type, addr, Tuple::InsertBefore, where);
    Tuple *b = Tuple::MakeTmpUnary(0x50d, cls->type, cls, Tuple::InsertBefore, where);
    tmp->sym->def = Tuple::MakeIntrinsic(0, type, tmp, a->dst, b->dst, 0, 0, 0x21b, Tuple::InsertBefore, where);
    Tuple *copy = Tuple::Copy(tmp, MEMPOOL_DEFAULT);
    copy->prev = saved;
    return copy;
}
