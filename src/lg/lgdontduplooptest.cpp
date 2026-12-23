// Tells whether the test of a loop must not be copied in front of it.
struct tagSYM;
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
};
struct tagEDGE {
    tagEDGE *next;
    tagEDGE *next_in;
    int field_8;
    struct tagBLOCK *block;
};
struct tagBLOCK {
    int field_0;
    tagBLOCK *next;
    tagEDGE *in;
    tagEDGE *out;
    int field_10, field_14;
    unsigned flags;
    Tuple *first;
    Tuple *last;
    char field_24[0xc];
    struct tagFUNC *func;
    char field_34[0x3c];
    int state;
};
struct tagFUNC {
    char field_0[8];
    tagBLOCK **blocks;
    char field_c[0x24];
    struct FUNCENTRY *entries;
    char field_34[0x30];
    int uses;
    char field_68[0x7c];
    unsigned flags;
};
struct TLSSTATE {
    char field_0[0x10734];
    int profile;
};
extern __declspec(thread) TLSSTATE tls_8;

int PogoAllowZeroTripTest(Tuple *);
// @ 0x100483b0 forced 0,3,11,12,4,6,8,10,14,15,16,5,13/1,2,7,9
int LgDontDupLoopTest(tagBLOCK *block)
{
    if (tls_8.profile && ((int *)block->last->prev->reg)[4])
        return 1;
    for (Tuple *t = block->first->next; t != block->last; t = t->next) {
        unsigned char kind = t->kind;
        if (kind == 0x12 && *(unsigned short *)((char *)t + 0x48) == 0xde)
            return 1;
        if (kind == 0x15 && t->opcode == 0x555)
            return 1;
        if (tls_8.profile && !PogoAllowZeroTripTest(t))
            return 1;
    }
    return 0;
}
