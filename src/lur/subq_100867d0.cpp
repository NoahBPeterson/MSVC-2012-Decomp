// build: ltcg
// LurLoopIsOneIfIteration: do { if (cond) body } while (once) - the loop body runs at most one iteration.

enum LUR_ANALYSIS_RESULT { LUR_OK = 0, LUR_KILLED = 0x1d, LUR_MAY_CHANGE = 0x1e };

struct tagBLOCK;
struct tagLUR;
struct tagLOOP;
struct tagSYM;
struct SsrLabel;
struct GREDGE;

class TupleType {
public:
    unsigned bits;
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    int opcode;                                         // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char iflags;                               // 0x0d
    unsigned char field_e;                              // 0x0e
    unsigned char condition;                            // 0x0f
    TupleType type;                                     // 0x10
    int field_14;                                       // 0x14
    union { Tuple *prev; Tuple *udLink; };               // 0x18
    void *block;                                        // 0x1c
    unsigned short line;                                // 0x20
    unsigned short field_22;                            // 0x22
    union { int field_24; tagSYM *sym; SsrLabel *ssr; }; // 0x24
    union {                                             // 0x28
        int field_28;
        tagSYM *reg;
        tagBLOCK *bb;
        __int64 ival;
        struct { int low; int high; } icon;
    };
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34

    static Tuple *__fastcall FindPrevInstrBB(Tuple *t);
};

struct tagSYM {
    char field_0[8];                                    // 0x00
    unsigned char kind;                                 // 0x08
    unsigned char field_9;                              // 0x09
    unsigned char field_a;                              // 0x0a
    unsigned char field_b;                              // 0x0b
    void *base;                                         // 0x0c
    char field_10[8];                                   // 0x10
    Tuple *def;                                         // 0x18
    char field_1c[4];                                   // 0x1c
    unsigned number;                                    // 0x20
    tagSYM *field_24;                                   // 0x24
};

#pragma pack(push, 1)
struct SsrLabel {
    char field_0[0x37];                                 // 0x00
    Tuple *tuple;                                       // 0x37
};
#pragma pack(pop)

struct GREDGE {
    GREDGE *next_succ;                                  // 0x00
    char field_4[8];                                    // 0x04
    void *dst;                                          // 0x0c
};

struct tagBLOCK {
    char field_0[0xc];                                  // 0x00
    GREDGE *succs;                                      // 0x0c
    char field_10[0xc];                                 // 0x10
    Tuple *first;                                       // 0x1c
    Tuple *end;                                         // 0x20
};

struct tagLUR {
    char field_0[0x44];                                 // 0x00
    Tuple *step;                                        // 0x44
    Tuple *iv;                                          // 0x48
};

struct tagLOOP {
    tagLOOP *next;                                      // 0x00
    tagLOOP *child;                                     // 0x04
    char field_8[8];                                    // 0x08
    void *field_10;                                     // 0x10
    tagBLOCK *head;                                     // 0x14
    tagBLOCK *tail;                                     // 0x18
    char field_1c[0x24];                                // 0x1c
    tagLUR *lur;                                        // 0x40
    char field_44[4];                                   // 0x44
    Tuple *limit;                                       // 0x48
};

extern const unsigned long RegAttrib[];

int __fastcall LurLoopTailIsTrivial(tagLOOP *loop);
int __fastcall LurTupIsRegionConstWithAnalysis(tagLOOP *loop, Tuple *t, LUR_ANALYSIS_RESULT *result,
                                               Tuple **where);

// This walk preserves edx, in which the caller below keeps the block.
__declspec(noinline) Tuple *__fastcall Tuple::FindPrevInstrBB(Tuple *t)
{
    for (t = t->prev; t; t = t->prev) {
        if (t->iflags & 1)
            return t;
        if (t->kind == 0x19)
            break;
    }
    return 0;
}

static __forceinline int IsInteger(const TupleType &type)
{
    int mask = (1 << type.BaseType()) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsRegOrSym(unsigned char kind)
{
    int found = (1 << kind) & 6;
    if (found)
        return found;
    return 0;
}

static __forceinline int IsMemory(unsigned char kind)
{
    // Keeps this mask apart from the one above: the original shifts twice.
    __assume(kind != 0xff);
    int found = (1 << kind) & 0x60;
    if (found)
        return found;
    return 0;
}

// Volatile, because the original reads the field again for every use.
static __forceinline Tuple *Read_next(Tuple *t) { return *(Tuple *volatile *)&t->next; }

static __forceinline tagBLOCK *Read_head(tagLOOP *loop) { return *(tagBLOCK *volatile *)&loop->head; }
static __forceinline Tuple *Read_end(tagBLOCK *block) { return *(Tuple *volatile *)&block->end; }

// The assertion makes the comparison one with the number, as in the original.
static __forceinline int KindOf(tagSYM *sym)
{
    int kind = sym->kind;
    __assume(kind <= 0xff);
    return kind;
}

// Whether t is a leaf that has a definition: not a machine register that has none.
static __forceinline int HasDefinition(Tuple *t)
{
    if (!IsRegOrSym(t->kind) && !IsMemory(t->kind))
        return 0;
    return t->kind != 1 || !t->reg || KindOf(t->reg) != 1 || !(RegAttrib[t->reg->number] & 4);
}

// Volatile, because the original reads the low half again for the comparison with -1.
static __forceinline int IsOne(Tuple *t) { return *(volatile int *)&t->icon.low == 1 && t->icon.high == 0; }

// Whether the block has two successors, and block is one of them.
static __forceinline int HasOnlyTwoSuccessors(tagBLOCK *head, tagBLOCK *block)
{
    int n = 0;
    int seen = 0;
    for (GREDGE *e = head->succs; e; e = e->next_succ) {
        seen = seen || e->dst == block;
        n++;
    }
    return n == 2 && seen;
}

// @ 0x100867d0 forced 0,1,2,3,5,6,7,8,9,10,11,12,13,44,45,4~,14,15,16,17,18,19,20,24,25,26,28,32,33,34,21,22,23/27,29,30,31,35,36,37,38,39,40,41,42,43; lines docs/forced/100867d0.txt
int __fastcall LurLoopIsOneIfIteration(tagLOOP *loop)
{
    tagLUR *lur;
    tagBLOCK *head;
    Tuple *br;
    Tuple *cmp;
    Tuple *s0;
    tagSYM *ivsym;
    Tuple *step;
    // What the analysis says besides yes or no; nobody reads it. The second call has the two stack slots the other way
    // round, so one of the two arguments is cast.
    Tuple *unused2, *unused1;

    if (loop->child)
        return 0;
    lur = loop->lur;
    if (!lur)
        return 0;
    step = lur->step;
    if (!IsOne(step) && step->ival != -1)
        return 0;
    head = Read_head(loop);
    br = Tuple::FindPrevInstrBB(head->end);
    if (!br)
        return 0;
    if (br->kind != 0x11)
        return 0;
    cmp = head->first;
    for (head = Read_head(loop); cmp != Read_end(head); cmp = cmp->next)
        if ((cmp->iflags & 1) && cmp->opcode != 0x529)
            break;
    if (!(cmp->iflags & 1))
        return 0;
    if (cmp->opcode != 0x53d)
        return 0;
    if (!IsInteger(cmp->type))
        return 0;
    if ((br->condition & 0x1f) != 2)
        return 0;
    if (br->src->next->sym->def != cmp)
        return 0;
    ivsym = 0;
    if (lur->iv)
        ivsym = lur->iv->sym;
    s0 = cmp->src;
    if (IsRegOrSym(s0->kind) && ivsym == s0->sym &&
        LurTupIsRegionConstWithAnalysis(loop, s0->next, (LUR_ANALYSIS_RESULT *)&unused1, &unused2))
        loop->limit = s0->next;
    else {
        if (!IsRegOrSym(Read_next(s0)->kind))
            return 0;
        if (ivsym != Read_next(s0)->sym)
            return 0;
        if (!HasDefinition(s0) ||
            !LurTupIsRegionConstWithAnalysis(loop, s0, (LUR_ANALYSIS_RESULT *)&unused2, &unused1))
            return 0;
        loop->limit = s0;
    }
    if (loop->tail == br->src->ssr->tuple->bb) {
        if (HasOnlyTwoSuccessors(loop->head, loop->tail))
            return LurLoopTailIsTrivial(loop);
    }
    return 0;
}
