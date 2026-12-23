// Adds an arc around a region with the given count, gives its branches even probabilities, and generates its counts.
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
tagARC *FgAddArc(tagFUNC *, tagBLOCK *, tagBLOCK *);
void PogoFgGenCountsRegion(tagBLOCK *, tagBLOCK *, __int64);
struct tagGRAPH;
struct tagGRAPHEDGE;
void GrDeleteEdge(tagGRAPH *, tagGRAPHEDGE *);
// @ 0x1020ae70 forced frame align pad
void PogoFgCreateZeroCountProbabilities(tagFUNC *func, tagBLOCK *entry, tagBLOCK *exit, __int64 count)
{
    tagARC *arc = FgAddArc(func, entry->prev, entry);
    arc->counted = true;
    arc->count = count;
    tagBLOCK *stop = exit->next;
    for (tagBLOCK *b = entry; b != stop; b = b->next) {
        b->field_bc = 0;
        Tuple *last = b->end->prev;
        if (last->kind == 0x11 && IS_CBRANCH(last) && last->opcode != 0x54d) {
            tagPROBEINFO *probe = last->probe;
            probe->notTaken = 50;
            probe->taken = 50;
        }
        for (tagARC *a = b->succs; a; a = a->nextSucc)
            a->counted = false;
    }
    PogoFgGenCountsRegion(entry, exit, count);
    GrDeleteEdge((tagGRAPH *)func->graph, (tagGRAPHEDGE *)arc);
}
