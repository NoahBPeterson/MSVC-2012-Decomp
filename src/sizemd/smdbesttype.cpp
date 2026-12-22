// Picks the narrower of two leaf types when the first leaf can be retyped without losing its value.
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short size() const { return (unsigned short)bits & 0xfff; }
};
struct tagSYM;
struct tagREGINFO {
    char field_0[0x24];
    int size;                       // 0x24
};
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    tagREGINFO *base;               // 0x0c
    char field_10[0x20];
    unsigned char bits;             // 0x30
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    char field_d[3];
    TupleType type;                 // 0x10
    char field_14[8];
    unsigned field_1c;
    char field_20[4];
    tagSYM *sym;                    // 0x24
};
int SzoLeafChangeable(Tuple *, int);
// @ 0x10141e00 forced 0,1,2,4,5,6,7,8,14,15,9,10,11,12,13/3
TupleType SmdBestType(Tuple *a, Tuple *b)
{
    if (a->type.size() == 1 || !SzoLeafChangeable(a, 4))
        return a->type;
    unsigned char kind = a->kind;
    if (kind == 7)
        return b->type;
    if (a->field_1c & 0x100)
        return a->type;
    if (!((1 << kind & 6) && a->sym->kind == 3) && kind == 1) {
        tagSYM *sym = a->sym;
        if (b->type.size() > sym->base->size)
            return a->type;
        unsigned char bits = sym->bits;
        if (bits) {
            unsigned char shift = bits - 1;
            if (b->type.size() > 1i64 << shift)
                return a->type;
        }
    }
    return b->type;
}
