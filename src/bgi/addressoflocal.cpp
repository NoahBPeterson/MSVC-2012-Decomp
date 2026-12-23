// Makes a tuple for the address of a local, copied through a temporary for one storage class.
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
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *Copy(Tuple *, enum tagMEMPOOL);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
};
struct tagMOD;
struct tagSYMBOL;
struct initil;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    int field_4;
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
    int alignment;                  // 0x43
    char field_47[13];
    tagSYMBOL **field_54;           // 0x54
    struct tagFUNCINFO *info;       // 0x58
    unsigned field_5c;
};
#pragma pack(pop)
struct tagSYM { TupleType type; };
enum tagMEMPOOL { POOL_DEFAULT };
tagSYM *SSGetBESym(tagSYMBOL *);
void ChangeToAddress(Tuple *);
class Tuple2 {
public:
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
};
// @ 0x101c3ad0 exact
Tuple *AddressOfLocal(tagSYMBOL *sym, Tuple *where)
{
    tagSYM *s = SSGetBESym(sym);
    Tuple *addr = Tuple::MakeSym(0x4fc, s->type, s);
    ChangeToAddress(addr);
    if (sym->field_35 == 0x26) {
        Tuple *tmp = Tuple::MakeTmpVar(addr->type);
        Tuple *move = Tuple::MakeUnary(0x510, addr->type, tmp, addr, Tuple::InsertBefore, where);
        addr = Tuple::Copy(move->dst, POOL_DEFAULT);
    }
    return addr;
}
