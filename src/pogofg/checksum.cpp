// The profile's view of a function: a checksum of the tuples that carry probes, and the counts of loop back edges.
class Tuple;
struct TargetSym {
    char field_0[0x35];
    unsigned char kind;
};
struct LabelTarget;
#pragma pack(push, 1)
struct LabelSym {
    char field_0[0x37];
    LabelTarget *target;
};
#pragma pack(pop)
struct tagBLOCK;
struct LabelTarget {
    char field_0[0x28];
    tagBLOCK *block;
};
struct BranchCounts {
    char field_0[0x20];
    __int64 taken, notTaken;
};
struct SwitchBody { Tuple *first; };

enum {
    KIND_DATA = 4, KIND_BRANCH = 0x11, KIND_ENTRY = 0x13, KIND_CALL = 0x1a, SYM_INTRINSIC = 0x1f,
    OP_CALL = 0x545, OP_SWITCH = 0x579, OP_57B = 0x57b,
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;                            // +8
    unsigned char kind;                              // +0xc
    char field_d[0x18 - 0xd];
    Tuple *prev;                                     // +0x18
    char field_1c[8];
    LabelSym *label;                                 // +0x24
    BranchCounts *counts;                            // +0x28
    TargetSym *target;                               // +0x2c
    Tuple *src;                                      // +0x30
    char field_34[8];
    SwitchBody *body;                                // +0x3c
};
struct tagARC {
    int field_0;
    tagARC *next;
    tagBLOCK *from, *to;                             // +8, +0xc
    char field_10[8];
    __int64 count;                                   // +0x18
};
struct tagBLOCK {
    char field_0[8];
    tagARC *preds;
    char field_c[0x14];
    Tuple *end;                                      // +0x20
};

extern "C" unsigned __cdecl _rotl(unsigned, int);
#pragma intrinsic(_rotl)
int PogoTupNeedsSimpleProbe(Tuple *t);
int PogoTupNeedsValueProbe(Tuple *t);

// The kind behind an assertion: it is loaded into a register before it is compared.
template<class T> static __forceinline unsigned char KindOf(T *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline int IsData(Tuple *t)
{
    int isData = KindOf(t) == KIND_DATA;
    __assume(t != 0);
    return isData;
}

// @ 0x1020aaa0 exact
long PogoFgComputeChecksumHelper(long hash, Tuple *t)
{
    for (; t; t = t->next) {
        if (PogoTupNeedsSimpleProbe(t) || PogoTupNeedsValueProbe(t) ||
            (t->kind == KIND_CALL && KindOf(t->target) != SYM_INTRINSIC) || t->opcode == OP_SWITCH ||
            t->opcode == OP_57B) {
            hash = _rotl(hash, 5) ^ t->kind;
            if (t->opcode == OP_CALL && t->src)
                hash = _rotl(hash, 5) ^ IsData(t->src);
        }
        if (t->opcode == OP_SWITCH)
            hash = PogoFgComputeChecksumHelper(hash, t->body->first);
    }
    return hash;
}

static __forceinline SwitchBody *BranchBody(Tuple *t) { SwitchBody *b = t->body; __assume(t != 0); return b; }
static __forceinline int IsConditionalBranch(Tuple *t)
{
    return t->kind == KIND_BRANCH &&
           (BranchBody(t) || t->opcode == 0x54d ||
            (t->opcode > 0x5bb && t->opcode < 0x71d && t->opcode != 0x627 && t->opcode != 0x63f &&
             t->opcode != 0x6ae && t->opcode != 0x6af));
}

// @ 0x1020a3f0 exact
__int64 PogoFgBackArcCount(tagARC *arc)
{
    Tuple *branch = arc->from->end->prev;
    if (IsConditionalBranch(branch)) {
        BranchCounts *counts = branch->counts;
        if (branch->src->label->target->block == arc->to)
            return counts->taken;
        return counts->notTaken;
    }
    __int64 total = 0;
    for (tagARC *pred = arc->from->preds; pred; pred = pred->next) {
        if (pred->from->end->prev->kind == KIND_ENTRY)
            total += pred->count;
        else
            total += PogoFgBackArcCount(pred);
    }
    return total;
}
