// Makes the tuple a metadata token stands for: a code address for a function, else a variable of the pointer type.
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
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *MakeCodeAddr(unsigned long, tagSYMBOL *);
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
struct tagCILMETASCOPE;
struct TLSSTATE { char field_0[0xdc98]; TupleType ptrType; };
extern __declspec(thread) TLSSTATE tls_8;
tagSYMBOL *MSILMakeSsrFromToken(tagCILMETASCOPE *, unsigned long);
tagSYM *SymMakeUserVar(tagSYMBOL *);
// @ 0x101ff5a0 forced frame align pad
Tuple *MSILMakeSymTupleFromToken(tagCILMETASCOPE *scope, unsigned long token)
{
    tagSYMBOL *sym = MSILMakeSsrFromToken(scope, token);
    Tuple *t;
    if (sym->storage == 4) {
        t = Tuple::MakeCodeAddr(0x505, sym);
        t->token = token;
    } else {
        TLSSTATE *state = &tls_8;
        __assume(state != 0);
        t = Tuple::MakeSym(0x4fd, state->ptrType, SymMakeUserVar(sym));
    }
    return t;
}
