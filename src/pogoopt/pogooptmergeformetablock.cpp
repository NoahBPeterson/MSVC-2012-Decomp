// Folds a block into the meta block: its edges move to the meta block, edges between the two go, and the block leaves the list.
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagREGION;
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
    static void Free(Tuple *);
    static void Unlink(Tuple *);
};
struct tagSYMBOL;
struct tagBLOCK;
struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *sink;
};
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *preds;
    tagARC *succs;
    int field_10[3];
    Tuple *first;
    Tuple *last;
    char pad_24[0xb8 - 0x24];
    int order;
    char pad_bc[0xd0 - 0xbc];
    __int64 count;
};
struct tagGRAPH;
struct tagFUNC {
    tagSYMBOL *sym;
    int field_4;
    tagGRAPH *graph;
    char pad_c[0x48 - 0xc];
    int lineBase;
    char pad_4c[0xe4 - 0x4c];
    int flags;
};
struct TRACEBLOCK {
    TRACEBLOCK *next;
    tagBLOCK *block;
};
struct tagTRACE {
    tagTRACE *next;
    TRACEBLOCK *blocks;
};
struct tagREGION {
    int field_0;
    int kind;
    int field_8[2];
    tagREGION *parent;
    char pad_14[0x5c - 0x14];
    Tuple *begin;
};
extern __declspec(thread) tagFUNC *tls_dccc;
extern __declspec(thread) int tls_dc50;
struct tagGRAPHEDGE;
void FgChangeSink(tagARC *, tagBLOCK *, tagFUNC *);
void FgChangeSource(tagARC *, tagBLOCK *, tagFUNC *);
void GrDeleteEdge(tagGRAPH *, tagGRAPHEDGE *);
// @ 0x10214e00 forced 0,1,3,2,4,5,6,8,7,9,10,11,12,13,14; reg _arc$1 eax
tagBLOCK *PogoOptMergeForMetaBlock(tagFUNC *func, tagBLOCK *meta, tagBLOCK *b)
{
    tagARC *next;
    for (tagARC *arc = b->preds; arc; arc = next) {
        next = arc->nextIn;
        if (arc->source == meta)
            GrDeleteEdge(func->graph, (tagGRAPHEDGE *)arc);
        else
            FgChangeSink(arc, meta, func);
    }
    for (tagARC *arc = b->succs; arc; arc = next) {
        next = arc->nextOut;
        if (arc->sink == meta)
            GrDeleteEdge(func->graph, (tagGRAPHEDGE *)arc);
        else
            FgChangeSource(arc, meta, func);
    }
    meta->last = b->last;
    Tuple::Unlink(b->first);
    Tuple::Free(b->first);
    if (b->prev)
        b->prev->next = b->next;
    if (b->next)
        b->next->prev = b->prev;
    return meta;
}
