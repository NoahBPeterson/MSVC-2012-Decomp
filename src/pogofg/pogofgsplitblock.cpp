// Gives the new block of a split the count of the old one, or the taken count of the branch before a jump.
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
    static Tuple *FindPrevInstr(Tuple *);
};
struct tagARC;
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *preds;
    tagARC *succs;
    char field_10[0xc];
    Tuple *first;
    Tuple *end;
    char field_24[0x98];
    unsigned char field_bc;
    char field_bd[0x13];
    __int64 count;
};
struct tagARC {
    tagARC *nextSucc;
    tagARC *nextPred;
    tagBLOCK *from;
    tagBLOCK *to;
    int field_10;
    int field_14;
    __int64 count;
    bool counted;
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;
};
#pragma pack(push, 1)
struct tagSYM {
    char field_0[0x35];
    char kind35;
    char field_36;
    Tuple *label;
};
#pragma pack(pop)
struct tagPROBEINFO {
    char field_0[0x20];
    __int64 taken;
    __int64 notTaken;
};
#define IS_CBRANCH_OP(op) \
    ((op) == 0x54d || ((op) > 0x5bb && (op) < 0x71d && (op) != 0x627 && (op) != 0x63f && \
                        (op) != 0x6ae && (op) != 0x6af))
#define IS_CBRANCH(t) ((t)->field_3c || IS_CBRANCH_OP((unsigned long)(t)->opcode))

// The kind goes through an asserted value: c2 gives it a register of its own, which `prev` then avoids, and folds the
// read into the compare afterwards. The assertion is invented.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind != 0);
    return kind;
}

// @ 0x1020ec70 exact
void PogoFgSplitBlock(tagBLOCK *block, tagBLOCK *old, Tuple *t)
{
    __int64 count = old->count;
    unsigned char kind = t->kind;
    if (kind == 0x19 || kind == 0x1a || (kind == 0x11 && !IS_CBRANCH(t))) {
        Tuple *prev = Tuple::FindPrevInstr(t);
        if (prev && KindOf(prev) == 0x11 && IS_CBRANCH(prev) && prev->probe)
            count = prev->probe->notTaken;
    }
    block->count = count;
    block->field_bc = 1;
}
