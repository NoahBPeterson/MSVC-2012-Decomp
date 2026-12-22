// Whether a tuple assigns the function's return value through a hidden return buffer.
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
    static Tuple *FindDefSym(Tuple *, tagSYM *, Tuple **);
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
struct tagFUNC;
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    int field_8;
    tagSYM *base;
};
// @ 0x101c87a0 forced 0,1,2,7,8,9,10,3,4,5,6,11,12
int IsRetAssigment(tagFUNC *fn, Tuple *t, Tuple *end)
{
    Tuple *s = t->dst->src;
    if (!s || !s->sym)
        return 0;
    tagSYM *base = s->sym->base;
    tagSYMBOL *symbol = base->symbol;
    if (!symbol) {
        Tuple *at;
        Tuple *def = Tuple::FindDefSym(t, base, &at);
        if (def->opcode != 0x114)
            return 0;
        s = def->src->src;
        if (!s || !s->sym)
            return 0;
        symbol = s->sym->base->symbol;
        if (!symbol)
            return 0;
    }
    if (symbol->storage == 1 && (symbol->field_3f & 0xe) == 6 && symbol->field_35 == 0x26)
        return 1;
    return 0;
}
