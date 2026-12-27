// Runs a compare heuristic on the compare that feeds a block's conditional branch, or gives -1 when it does not apply.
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
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *first;
    Tuple *last;
    char field_24[0x94];
    unsigned number;
};
extern const __int64 Opcode_dope[];
// @ 0x10083020 forced 0,1,9,10,11,14,2/3,4,5,6,7,8,12,13
int BpCmpHeuristicTemplate(tagBLOCK *block, int (*heuristic)(Tuple *))
{
    Tuple *branch = block->last->prev;
    if (branch->kind == 0x11) {
        if (!branch->field_3c) {
            unsigned op = branch->opcode;
            if (!(op == 0x54d || (op > 0x5bb && (unsigned)branch->opcode < 0x71d && op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af)))
                return -1;
        }
        if (!(branch->flags & 8)) {
            Tuple *cmp = branch->src->next->sym->def;
            unsigned op = cmp->opcode;
            if (op && op < 0x4f5 && (Opcode_dope[op] & 0x80000000))
                return heuristic(cmp);
        }
    }
    return -1;
}
