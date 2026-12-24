// The opcode heuristic of the static branch prediction: a comparison with a constant.
struct tagSYM;
struct tagBLOCK;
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
    __int64 value;
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *FindProperDefSymBBLimited(Tuple *, tagSYM *, Tuple **, int);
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
unsigned char BpGetCondCode(Tuple *);
int IsLeafPointer(Tuple *);
int BpIsIntConst(Tuple *);
int BpIsNot0Result(Tuple *);

// The base type's group: 1 to 4 are the integer types.
static __forceinline int BaseTypeIn(Tuple *leaf, int types)
{
    int found = 1 << (leaf->type.bits >> 12 & 0x1f) & types;
    if (!found)
        return 0;
    return found;
}

// For a compare t: 1 when the branch on its result is likely, 0 when it is unlikely, -1 when nothing is known.
// @ 0x10222e70 open 98% other: whole; with conv dead=2,3 on FindProperDefSymBBLimited the leaf runs in edx, not esi. With one variable for left and leaf (constant = leaf; leaf = leaf->next), that line and cse L17#1=off, 11 bytes differ: isExcept = 1 stands before the test of def, the original has it after the compare with 0xe
int BpOpcodeHeuristicHelper(Tuple *t)
{
    if ((t->type.bits & 0x1f000) == 0x5000) {
        switch (BpGetCondCode(t)) {
        case 1: return 0;
        case 2: return 1;
        default: return -1;
        }
    }
    Tuple *left = t->src;
    if (IsLeafPointer(left) || IsLeafPointer(left->next))
        return -1;
    Tuple *leaf;
    Tuple *constant;
    if (BaseTypeIn(left, 0x1e) && BpIsIntConst(left->next)) {
        constant = left->next;
        leaf = left;
    } else if (BaseTypeIn(left->next, 0x1e) && BpIsIntConst(left)) {
        leaf = left->next;
        constant = left;
    } else {
        switch (BpGetCondCode(t)) {
        case 1: return 0;
        case 2: return 1;
        default: return -1;
        }
    }
    Tuple *last;
    Tuple *def;
    if (!(1 << leaf->kind & 6) || !(def = leaf->sym->def))
        def = Tuple::FindProperDefSymBBLimited(t, leaf->sym, &last, 10);
    int isExcept = 1;
    if (!def || def->kind != 0xe)
        isExcept = 0;
    int not0 = BpIsNot0Result(def);
    __int64 value;
    if (1 << constant->kind & 0x180)
        value = constant->value;
    else
        value = 0;
    switch (BpGetCondCode(t)) {
    case 1:
        return value != 0 || not0 ? 0 : 1;
    case 2:
        return value != 0 || not0 ? 1 : 0;
    }
    if (value != 0)
        return -1;
    BpGetCondCode(t);  // the original makes this call and does not use its result
    switch (BpGetCondCode(t)) {
    case 3:
    case 5:
        return isExcept ? 0 : -1;
    case 4:
    case 6:
        return isExcept ? 1 : -1;
    }
    return -1;
}
