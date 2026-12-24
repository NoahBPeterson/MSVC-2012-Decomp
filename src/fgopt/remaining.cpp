// Other fgopt.obj routines.
struct tagSYM;
class Tuple;

// What this file reads of a label's symbol.
#pragma pack(push, 1)
struct LabelSym {
    char field_0[0x37];
    Tuple *label;                  // 0x37
};
#pragma pack(pop)

class Tuple {
public:
    void *vtable;                  // 0x00
    Tuple *next;                   // 0x04
    unsigned long opcode;          // 0x08
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d
    unsigned char field_e;         // 0x0e
    unsigned char condition;       // 0x0f: the condition code in its low five bits
    char field_10[0x14];
    LabelSym *sym;                 // 0x24
    tagSYM *reg;                   // 0x28
    int field_2c;
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34
    int field_38;
    Tuple *condSetterList;         // 0x3c

    static Tuple *__fastcall FindNextLabelOrInstr(Tuple *t);
    static Tuple *__fastcall FindDstRegInterf(Tuple *t, tagSYM *sym);
    static int __fastcall HasBranchLabel(Tuple *t);
};

unsigned char __fastcall FgCanRemoveLabel(Tuple *label);
Tuple *__fastcall FgMakeGoto(Tuple *label, Tuple *before);
void __fastcall FgRemoveBranch(Tuple *branch);
void __fastcall PogoTupCondToUncondBranch(Tuple *branch, int taken);
int __fastcall ItfSymsTotalInterf(tagSYM *a, tagSYM *b);

extern const unsigned char TupCCInverse[];
extern const unsigned long TupCCChain[];
extern __declspec(thread) int tls_1073c;            // the profile mode
extern __declspec(thread) char *tls_113f4;          // the registers' symbols

#define FLAGS_SYM ((tagSYM *)(tls_113f4 + 0x89e4))
#define CC(byte) ((byte) & 0x1f)

// The kinds of a set that a tuple's kind is in.
static __forceinline int KindIn(unsigned char kind, int set)
{
    int mask = (1 << kind) & set;
    if (!mask)
        return 0;
    return mask;
}

// Whether an instruction is one of the machine's compares.
static __forceinline bool IsMachineCompare(unsigned long opcode)
{
    if (opcode == 0x54d)
        return true;
    if (opcode <= 0x5bb)
        return false;
    return opcode < 0x71d && opcode != 0x627 && opcode != 0x63f && opcode != 0x6ae && opcode != 0x6af;
}

static __forceinline Tuple *NextOf(Tuple *t)
{
    __assume(t != 0);
    return t->next;
}

// The register of a branch's second operand, if it has one.
static __forceinline tagSYM *SecondReg(Tuple *branch)
{
    return NextOf(branch->src) ? NextOf(branch->src)->reg : 0;
}

// The label a branch goes to.
static __forceinline Tuple *Target(Tuple *branch)
{
    return branch->src->sym->label;
}

// @ 0x101c2520 forced 0,1,2,3,4,5,6,7,8,9,10,52,53,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,31,32,27,28,29,30,33,34,35,36,37,38,39,40,41,42,43,44,45,48,49,50,51,46,47; speed off; counts entry=0 fill; reg _op$1 ebx; frame align pad
Tuple *__fastcall FgRemoveRedundantJcc(Tuple *jcc)
{
    int flagsSet = 0;
    Tuple *t = jcc;
    while ((t = Tuple::FindNextLabelOrInstr(t)) != 0) {
        unsigned char kind = t->kind;
        if (kind == 0x1a && !FgCanRemoveLabel(t))
            return 0;
        if (KindIn(kind, 0xa0000) || kind == 0xf)
            break;
        if (t->flags & 1) {
            if (Tuple::FindDstRegInterf(t, FLAGS_SYM))
                return 0;
            flagsSet = 1;
        }
    }
    if (!t)
        return 0;
    if (!flagsSet) {
        if (t->kind == 0x11 && !t->condSetterList) {
            unsigned long op = t->opcode;
            if (!IsMachineCompare(op) && Tuple::HasBranchLabel(t) && op != 0x54e && op != 0x54c && Target(t) == Target(jcc)) {
                // the next branch goes where this one goes
                Tuple *next = jcc->next;
                if (tls_1073c)
                    PogoTupCondToUncondBranch(jcc, 0);
                FgRemoveBranch(jcc);
                return next;
            }
        }
        if (t->opcode == 0x54e || t->opcode == 0x54c) {
            Tuple *go = FgMakeGoto(Target(jcc), jcc->next);
            if (tls_1073c)
                PogoTupCondToUncondBranch(jcc, 1);
            FgRemoveBranch(jcc);
            return go;
        }
    }
    if (t->kind != 0x11 || !t->condSetterList)
        return 0;
    unsigned char first = jcc->condition;
    unsigned cc = CC(t->condition);
    if (TupCCChain[cc] & (1 << CC(first))) {
        tagSYM *b = SecondReg(t);
        tagSYM *a = SecondReg(jcc);
        if (!b || !a || ItfSymsTotalInterf(a, b)) {
            // the second branch is never taken when the first is not
            if (tls_1073c == 2)
                PogoTupCondToUncondBranch(t, 1);
            FgRemoveBranch(t);
            return jcc;
        }
    }
    if (TupCCInverse[cc] != CC(first))
        return 0;
    Tuple *go = FgMakeGoto(Target(t), t->next);
    if (tls_1073c)
        PogoTupCondToUncondBranch(t, 1);
    FgRemoveBranch(t);
    return go;
}
