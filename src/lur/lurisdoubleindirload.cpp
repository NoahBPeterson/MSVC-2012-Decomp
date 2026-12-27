// Whether an operand's value comes from a load whose address is loaded or varies in the loop.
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
struct tagLOOP;
struct tagEDGE;
struct tagBLOCK {
    tagBLOCK *next;
    int field_4;
    tagEDGE *preds;
    char field_c[0x10];
    Tuple *first;
    Tuple *last;
};
struct tagEDGE {
    int field_0;
    int field_4;
    tagBLOCK *block;
};
struct tagTUPLIST;
struct tagLOOPINFO {
    int field_0;
    char field_4[0x40];
    Tuple *primary;         // 0x44
    Tuple *variable;        // 0x48
    char field_4c[0x10];
    tagTUPLIST *modified;   // 0x5c
};
struct tagSEC;
struct tagLOOP {
    tagLOOP *next;
    tagLOOP *child;
    int field_8;
    int field_c;
    tagBLOCK *entry;        // 0x10
    tagBLOCK *head;         // 0x14
    tagBLOCK *tail;         // 0x18
    char field_1c[0x24];
    tagLOOPINFO *info;      // 0x40
    tagSEC *secondary;      // 0x44
    int field_48;
    unsigned char flags;    // 0x4c
};
static __forceinline bool IsKind(unsigned char kind, int wanted)
{
    unsigned char copy = kind;
    __assume(copy <= 0x7f);
    return copy == wanted;
}
extern const unsigned long RegAttrib[];
int LurInvariantTree(tagLOOP *loop, Tuple *t, int);
int LurIsInstrInLoop(tagLOOP *loop, Tuple *t);
// @ 0x100882d0 forced 0,1,2,3,4,5,22,25,26,23,24,28,29,6,7,8,9,10,11,27,12,13,15,19,20,21,14/16,17,18
int LurIsDoubleIndirLoad(tagLOOP *loop, Tuple *leaf)
{
    if ((1 << leaf->kind & 6) && leaf->sym->def) {
        Tuple *def = leaf->sym->def;
        switch (def->opcode) {
        case 0x510:
        case 0x514:
        case 0x52c:
        case 0x52e:
            for (Tuple *src = def->src; src; src = src->next)
                if (LurIsDoubleIndirLoad(loop, src))
                    return 1;
            break;
        case 0x512:
            if (def->src->kind == 6) {
                Tuple *base = def->src->src;
                int bit = 1 << base->kind;
                if ((bit & 6) && base->sym->def)
                    return !LurInvariantTree(loop, base, 0);
                if (!(bit & 6) && !(bit & 0x60))
                    return 1;
                if (base->kind == 1 && base->reg && base->reg->kind == 1 && (RegAttrib[base->reg->number] & 4))
                    return 1;
                Tuple *link = base->prev;
                if (!link)
                    return 1;
                int number = link->field_14 & 3;
                if (IsKind((unsigned char)number, 1))
                    return 0;
                return LurIsInstrInLoop(loop, link->prev);
            }
            break;
        }
    }
    return 0;
}

