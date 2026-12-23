// Removes the dummy jumps that end blocks, with their edges, and threads the graph again.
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
    static void Remove(Tuple *, int);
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
struct tagGRAPH;
struct tagGRAPHNODE;
struct tagGRAPHEDGE;
tagGRAPHEDGE *GrFindEdge(tagGRAPHNODE *, tagGRAPHNODE *);
void GrDeleteEdge(tagGRAPH *, tagGRAPHEDGE *);
void FgThreadDFOAndFreeDeadCode(tagFUNC *);
struct TLSSTATE { char field_0[0x10768]; int dummyFlow; };
extern __declspec(thread) TLSSTATE tls_8;
// @ 0x1020e020 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; frame align pad; reg t208 edx
void PogoFgRemoveDummyFlow(tagFUNC *func)
{
    TLSSTATE *state = &tls_8;
    __assume(state != 0);
    if (!state->dummyFlow)
        return;
    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        Tuple *last = b->end->prev;
        if (last->opcode == 0x54d && !(last->flags & 8)) {
            tagBLOCK *target = last->src->sym->label->start;
            GrDeleteEdge((tagGRAPH *)func->graph, GrFindEdge((tagGRAPHNODE *)b, (tagGRAPHNODE *)target));
            Tuple::Remove(last, 0);
        }
    }
    FgThreadDFOAndFreeDeadCode(func);
}
