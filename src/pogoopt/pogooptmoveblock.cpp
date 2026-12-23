// Moves a block behind another, relinking blocks and tuples, and drops a jump at the end of the first that now goes to the next block, inverting a branch over it.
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
    static void Remove(Tuple *, int);
    static int HasBranchLabel(Tuple *);
    static void InvertCBranch(Tuple *);
    static void ReplaceBranchTarget(Tuple *, Tuple *, int);
};
struct tagSYMBOL;
struct tagREGION;
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    int field_8[5];
    Tuple *first;
    Tuple *last;
    char pad_24[0xb8 - 0x24];
    int order;
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
};
struct tagFUNC {
    tagSYMBOL *sym;
    int field_4;
    tagFLOWGRAPH *graph;
    char pad_c[0xe4 - 0xc];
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
// A jmp, as opposed to a jcc: the jcc opcodes are 0x5bc to 0x71c but for four.
static __forceinline int IsUncondBranch(Tuple *t)
{
    unsigned op;
    if (t->field_3c != 0)
        return 0;
    op = t->opcode;
    if (op == 0x54d)
        return 0;
    if (op <= 0x5bb)
        return 1;
    if (op >= 0x71d)
        return 1;
    return op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}
#pragma pack(push, 1)
struct LABELSYM {
    char pad_0[0x34];
    unsigned char storage;
    char pad_35[2];
    Tuple *label;
};
#pragma pack(pop)
static __forceinline LABELSYM *Target(Tuple *t) { return (LABELSYM *)t->src->sym; }
// @ 0x10214ef0 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg t424 ecx
void PogoOptMoveBlock(tagBLOCK *after, tagBLOCK *b, tagFUNC *func, int keep)
{
    tagBLOCK *oldNext = after->next;
    tagBLOCK *bNext = b->next;
    tagBLOCK *bPrev = b->prev;
    Tuple *afterEnd = after->last->prev;
    Tuple *bEnd = b->last->prev;
    Tuple *prevEnd = bPrev->last->prev;
    if (oldNext != b) {
        after->next = b;
        b->prev = after;
        after->last = b->first;
        b->next = oldNext;
        oldNext->prev = b;
        b->last = oldNext->first;
        bPrev->next = bNext;
        bNext->prev = bPrev;
        bPrev->last = bNext->first;
        afterEnd->next = after->last;
        after->last->prev = afterEnd;
        bEnd->next = b->last;
        b->last->prev = bEnd;
        prevEnd->next = bPrev->last;
        bPrev->last->prev = prevEnd;
    }
    if (!keep && afterEnd->kind == 0x11 && IsUncondBranch(afterEnd) && Tuple::HasBranchLabel(afterEnd)
        && !(afterEnd->flags & 8)) {
        Tuple *label = b->first->next;
        if (label->kind == 0x1a) {
            if (Target(afterEnd)->label != label) {
                Tuple *cond = afterEnd->prev;
                if (cond->kind != 0x11 || IsUncondBranch(cond) || Target(cond)->storage != 3
                    || Target(cond)->label != label || cond->opcode == 0x54d)
                    return;
                Tuple::InvertCBranch(cond);
                Tuple::ReplaceBranchTarget(cond, Target(afterEnd)->label, 0);
            }
            Tuple::Remove(afterEnd, 0);
        }
    }
}
