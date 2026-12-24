// MscQuestionCanBuild from misc.obj: may the code a conditional branch jumps around become a QUESTION tuple? There are two
// shapes. With an else part the skipped code is one assignment (or a value nobody keeps) and a goto, and the code at the
// label is another one with the same destination. Without one the skipped code is one assignment.
struct tagSYM;
class Tuple;

#pragma pack(push, 1)
struct tagSYM {
    char field_0[0xb];
    unsigned char field_b;                          // 0x0b
    char field_c[0xc];
    Tuple *def;                                     // 0x18, the one instruction that defines it
    char field_1c[0x1b];
    Tuple *label;                                   // 0x37, the label a label symbol stands for
};
#pragma pack(pop)

class Tuple {
public:
    void *vtable;
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;
    unsigned char condition : 5;                    // 0x0f
    Tuple *branch;                                  // 0x10, in a label's list of references: the branch that jumps there
    int field_14;
    Tuple *prev;                                    // 0x18
    char field_1c[8];
    tagSYM *sym;                                    // 0x24
    int field_28;
    int field_2c;
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;
    int field_3c;                                   // 0x3c
    static int HasBranchLabel(Tuple *t);
};

struct QuestionInfo {
    Tuple *branch;                                  // 0x00
    Tuple *otherBranch;                             // 0x04
    Tuple *keep;                                    // 0x08
    Tuple *label;                                   // 0x0c
    Tuple *end;                                     // 0x10
    Tuple *first;                                   // 0x14
    Tuple *second;                                  // 0x18
    Tuple *dst;                                     // 0x1c
    Tuple *firstValue;                              // 0x20
    Tuple *secondValue;                             // 0x24
    unsigned char condition;                        // 0x28
};

enum { KIND_REG = 1, KIND_SYM = 2, KIND_BRANCH = 0x11 };
enum { OP_ASSIGN = 0x510, OP_528 = 0x528 };

extern const unsigned char TupCCInverse[];
bool MscQuestionSkipDuringWalk(Tuple *t);
unsigned char MscAvoidGlobalRefetchingSym(tagSYM *sym);
unsigned char MscUnsafeQuestionArmLeaf(Tuple *t);
bool MscQuestionMatchLhs(Tuple *a, Tuple *b);

// The range test in two steps: written as one condition the compiler folds it into a subtraction.
static __forceinline bool IsGotoOpcode(int op)
{
    if (op == 0x54d)
        return false;
    if ((unsigned)op <= 0x5bb)
        return true;
    if ((unsigned)op >= 0x71d)
        return true;
    return op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline bool IsGoto(Tuple *t)
{
    return KindOf(t) == KIND_BRANCH && !t->field_3c && IsGotoOpcode(t->opcode);
}

static __forceinline Tuple *PrevOf(Tuple *t) { __assume(t != 0); return t->prev; }

// @ 0x1004e420 forced 0,3,4,5,6,7,8,9,15,16,17,18,22,23,10,1,2,19,20,38,39,40,11,13,14,24,25,64,65,66,67,68,69,26,27,28,29,30,31,41,43,47,48,49,50,51,63,12,21,44,45,46,52,53,54,55,61,62,42/32,33,34,35,36,37,56,57,58,59,60; frame align pad; speed off; counts entry=100 bi@25.0=0:0:0 bi@37.0=0:0:0 bi@49.0=0:0:0 bi@61.0=0:0:0 bi@73.0=0:0:0 bi@101.0=0:0:0 bi@149.0=0:0:0 @129=1 @130=2 fill; prio _first$1 last; prio _t$1 26; reg _end$1#1 edi
bool MscQuestionCanBuild(Tuple *t, QuestionInfo &info)
{
    Tuple *keep = 0;
    Tuple *second = 0;
    if (!Tuple::HasBranchLabel(t))
        return false;
    if (t->flags & 8)
        return false;
    Tuple *label = t->src->sym->label;
    unsigned char condition = TupCCInverse[t->condition];
    tagSYM *setter = t->src->next->sym;
    if (setter->def != PrevOf(t))
        return false;
    Tuple *first;
    Tuple *end;
    Tuple *dst;
    Tuple *firstValue;
    Tuple *secondValue;
    Tuple *p = label->prev;
    while (MscQuestionSkipDuringWalk(p))
        p = p->prev;
    if (IsGoto(p)) {
        for (Tuple *use = label->src; use; use = use->next) {
            if (use->branch != t)
                return false;
        }
        end = p->src->sym->label;
        Tuple *q = p->prev;
        while (MscQuestionSkipDuringWalk(q))
            q = q->prev;
        int opcode = q->opcode;
        first = q;
        Tuple *lhs;
        switch (opcode) {
        case OP_ASSIGN:
            lhs = q->dst;
            break;
        case OP_528:
            lhs = 0;
            break;
        default:
            return false;
        }
        firstValue = q->src;
        q = q->prev;
        while (MscQuestionSkipDuringWalk(q))
            q = q->prev;
        if (q != t)
            return false;
        q = label->next;
        while (MscQuestionSkipDuringWalk(q))
            q = q->next;
        opcode = q->opcode;
        second = q;
        switch (opcode) {
        case OP_ASSIGN:
            if (!lhs)
                return false;
            if (!MscQuestionMatchLhs(first, q))
                return false;
            break;
        case OP_528:
            if (lhs)
                return false;
            break;
        default:
            return false;
        }
        secondValue = q->src;
        q = q->next;
        while (MscQuestionSkipDuringWalk(q))
            q = q->next;
        if (q != end) {
            if (!IsGoto(q))
                return false;
            if (q->src->sym->label != end)
                return false;
            keep = q;
            end = q;
        }
        dst = lhs;
    } else {
        first = p;
        if (p->opcode != OP_ASSIGN)
            return false;
        dst = p->dst;
        end = label;
        firstValue = p->src;
        secondValue = dst;
        if (((1 << dst->kind) & ((1 << KIND_REG) | (1 << KIND_SYM))) || dst->kind == 3) {
            if (dst->sym->field_b & 0x80)
                return false;
            if (MscAvoidGlobalRefetchingSym(dst->sym))
                return false;
        }
        p = p->prev;
        while (MscQuestionSkipDuringWalk(p))
            p = p->prev;
        if (p != t)
            return false;
        p = 0;
    }
    if (MscUnsafeQuestionArmLeaf(firstValue))
        return false;
    if (MscUnsafeQuestionArmLeaf(secondValue))
        return false;
    info.branch = t;
    info.keep = keep;
    info.label = label;
    info.firstValue = firstValue;
    info.end = end;
    info.secondValue = secondValue;
    info.second = second;
    info.first = first;
    info.otherBranch = p;
    info.dst = dst;
    info.condition = condition;
    return true;
}
