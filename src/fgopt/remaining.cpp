// Other fgopt.obj routines.
#pragma pack(push, 1)
struct tagSYM;
class Tuple;
// The record a branch target operand names: the label stands unaligned at 0x37.
struct BranchTarget { char pad[0x37]; Tuple *label; };
#pragma pack(pop)

class Tuple {
public:
    void *vtable;                  // 0x00
    Tuple *next;                   // 0x04
    int opcode;                    // 0x08
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d
    unsigned char field_e;         // 0x0e
    unsigned char condition;       // 0x0f
    char pad_10[0x24 - 0x10];
    BranchTarget *target;          // 0x24
    tagSYM *reg;                   // 0x28
    int field_2c;                  // 0x2c
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34
    int field_38;                  // 0x38
    int field_3c;                  // 0x3c: set on a branch that tests a condition

    static Tuple *FindNextLabelOrInstr(Tuple *t);
    static Tuple *FindDstRegInterf(Tuple *t, tagSYM *sym);
    static int HasBranchLabel(Tuple *t);
};

extern __declspec(thread) int tls_1073c;      // the profile mode
extern __declspec(thread) char *tls_113f4;    // the table of physical registers
extern const unsigned long TupCCChain[];
extern const unsigned char TupCCInverse[];
unsigned char FgCanRemoveLabel(Tuple *t);
Tuple *FgMakeGoto(Tuple *label, Tuple *where);
void FgRemoveBranch(Tuple *t);
void PogoTupCondToUncondBranch(Tuple *t, int flag);
int ItfSymsTotalInterf(tagSYM *a, tagSYM *b);

static __forceinline int EndsBlock(unsigned char kind)
{
    int mask = (1 << kind) & 0xa0000;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsExtendedBranch(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

static __forceinline bool IsOtherBranch(unsigned op)
{
    return op != 0x54d && (op <= 0x5bb || IsExtendedBranch(op));
}

static __forceinline Tuple *TargetOf(Tuple *branch)
{
    return branch->src->target->label;
}

static __forceinline Tuple *NextOf(Tuple *t)
{
    __assume(t != 0);
    return t->next;
}

static __forceinline tagSYM *FlagsReg(Tuple *branch)
{
    return NextOf(branch->src) ? NextOf(branch->src)->reg : 0;
}


// @ 0x101c2520 forced 0,1,2,3,4,5,6,7,8,9,10,52,53,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,31,32,27,28,29,30,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51; frame align pad; prio _cc$1 first; prio _kind$1 first; reg _op$1 ebx; reg _kind$1 bl; reg _cc$1 bl; reg _t$1 edi
Tuple *FgRemoveRedundantJcc(Tuple *t)
{
    int seenInstr = 0;
    for (Tuple *s = Tuple::FindNextLabelOrInstr(t); s; s = Tuple::FindNextLabelOrInstr(s)) {
        unsigned char kind = s->kind;
        if (kind == 0x1a && !FgCanRemoveLabel(s))
            return 0;
        if (EndsBlock(kind) || kind == 0xf) {
            if (!seenInstr) {
                if (s->kind == 0x11 && s->field_3c == 0) {
                    unsigned op = s->opcode;
                    if (IsOtherBranch(op) && Tuple::HasBranchLabel(s) && op != 0x54e && op != 0x54c &&
                        TargetOf(s) == TargetOf(t)) {
                        Tuple *next = t->next;
                        if (tls_1073c)
                            PogoTupCondToUncondBranch(t, 0);
                        FgRemoveBranch(t);
                        return next;
                    }
                }
                if (s->opcode == 0x54e || s->opcode == 0x54c) {
                    Tuple *jump = FgMakeGoto(TargetOf(t), t->next);
                    if (tls_1073c)
                        PogoTupCondToUncondBranch(t, 1);
                    FgRemoveBranch(t);
                    return jump;
                }
            }
            if (s->kind != 0x11 || !s->field_3c)
                return 0;
            unsigned other = s->condition & 0x1f;
            unsigned char cc = t->condition;
            if (TupCCChain[other] & (1 << (cc & 0x1f))) {
                tagSYM *b = FlagsReg(s);
                tagSYM *a = FlagsReg(t);
                if (!b || !a || ItfSymsTotalInterf(a, b)) {
                    if (tls_1073c == 2)
                        PogoTupCondToUncondBranch(s, 1);
                    FgRemoveBranch(s);
                    return t;
                }
            }
            if (TupCCInverse[other] == (cc & 0x1f)) {
                Tuple *jump = FgMakeGoto(TargetOf(s), s->next);
                if (tls_1073c)
                    PogoTupCondToUncondBranch(s, 1);
                FgRemoveBranch(s);
                return jump;
            }
            return 0;
        }
        if (s->flags & 1) {
            if (Tuple::FindDstRegInterf(s, (tagSYM *)(tls_113f4 + 0x89e4)))
                return 0;
            seenInstr = 1;
        }
    }
    return 0;
}
