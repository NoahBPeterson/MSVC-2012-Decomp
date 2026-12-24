// build: ltcg
// Common-head merging of flow-graph blocks (fgopt.obj): two jumps to one label whose code before the jump is the same
// give one copy of it behind the label. The mirror of FgDoCommonTailMerge (commonTail.cpp).
// Built at link time: the original knows that MdmCanShrinkWrap leaves ecx alone.
#include "decls.h"

enum {
    KIND_CALL = 0x0e,
    KIND_RETURN = 0x0f,
    KIND_BRANCH = 0x11,
    KIND_SWITCH = 0x13,
    KIND_PRAGMA = 0x16,
};

enum {
    OPUSERLABEL = 0x59e,
    OPCBRANCH = 0x54d,       // a conditional branch whatever its condition
    OPEXITGOTO = 0x54e,      // a jump to the function's exit
    OPCOUNT = 0x4f5,         // ordinary opcodes are 1 .. OPCOUNT - 1
};

struct tagFUNC {
    char pad_0[0x5c];
    unsigned char field_5c;  // 0x5c
    char pad_5d[0xac - 0x5d];
    int field_ac;            // 0xac
    char pad_b0[0xe4 - 0xb0];
    unsigned attr;           // 0xe4
    unsigned attr2;          // 0xe8
};

#pragma pack(push, 1)
struct LabelSym {            // the symbol of a label tuple (Tuple +0x2c)
    char pad_0[0x47];
    unsigned short bits0 : 3;
    unsigned short isEHLabel : 1;   // a label the exception tables refer to: never moved or merged over
};
struct BranchTargetSym {     // the symbol of a branch's target operand (src +0x24)
    char pad_0[0x37];
    Tuple *label;            // 0x37: the label tuple
};
#pragma pack(pop)

// The thread's state from offset 8 on.
struct FgState {
    char pad_0[0xdcc4];
    tagFUNC *func;           // 0xdccc of the thread's block: the function being compiled
    char pad_1[0xdcec - 0xdcc8];
    int field_dcf4;
    char pad_2[0xdd00 - 0xdcf0];
    int field_dd08;
    char pad_3[0x10734 - 0xdd04];
    int profileMode;         // 0x1073c
};
struct ThreadState {
    char pad_0[8];
    FgState state;
};
__declspec(thread) ThreadState tls_0;

static __forceinline FgState *State()
{
    FgState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

// Its body tells the link that ecx is left alone.
__declspec(noinline) int __fastcall MdmCanShrinkWrap(tagFUNC *func)
{
    if (!tls_0.state.field_dcf4)
        return 0;
    if (FWvmSafe || !tls_0.state.field_dd08 || (func->attr & 0x4000000) || (func->attr2 & 0x60100)
        || (func->attr & 0xa81800) || (func->field_5c & 1) || tls_0.state.profileMode == 1
        || (func->attr2 & 0x2000000))
        return 0;
    return 1;
}

int __fastcall sub_10178a20(Tuple *a, Tuple *b, unsigned long n);

#define IS_CBRANCH_OP(op)                                                                       \
    ((op) == OPCBRANCH || ((op) > 0x5bb && (op) < 0x71d && (op) != 0x627 && (op) != 0x63f &&   \
                           (op) != 0x6ae && (op) != 0x6af))
#define IS_UNCOND_BRANCH(t) (!(t)->field_3c && !IS_CBRANCH_OP((unsigned long)(t)->opcode))

static __forceinline unsigned char kindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind != 0);
    return kind;
}

static __forceinline int IS_EH_LABEL(Tuple *t)
{
    int isEHLabel = ((LabelSym *)t->indirectSym)->isEHLabel;
    __assume(t != 0);
    return isEHLabel;
}

// @ 0x10177ff0 forced 0,40,41,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,25,26,28,29,30,38,39,35,36,56,57,58,63,64,37,48,46,47,61,62,22,23,24,20,21,31,32,33,34,51,52,42,43,55,44,45,49,50,59,60,27,65,53,54/66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88; frame align pad; speed off; counts entry=10000 bi@33.0=0:0:0 bi@49.0=0:0:0 fill L10#1=0/1 L10#2=0/1 L10#3=0/1 L10#4=1/0 L23#1=95/5 L28#1=95/5 L33#1=1/99 L33#2=99/1 L35#1=5/95 L35#2=5/95 L35#3=95/5 L35#4=1/9 L35#6=1/0 L37#1=80/20 L37#2=20/80 L44#1=60/40 L44#2=1/99 L44#3=90/10 L44#4=1/0 L44#12=99/1 L46#1=0/1 L46#2=1/0 L49#1=90/10 L49#6=95/5 L51#1=90/10 L53#1=1/0 L58#1=1/99 L60#1=1/0 L62#1=1/0 L64#1=70/30 L67#1=1/0 L69#1=95/5; prio _j2$1 28
int __fastcall FgDoCommonHeadMerge(tagFUNC *f, Tuple *j1, Tuple *j2)
{
    int sawSpecial = 0;
    int checkSpecial;
    if (MdmCanShrinkWrap(f) && f->field_ac)
        checkSpecial = 1;
    else
        checkSpecial = 0;

    if (!((unsigned long)j1->opcode > 0) || (unsigned long)j1->opcode >= OPCOUNT ||
        !((unsigned long)j2->opcode > 0) || (unsigned long)j2->opcode >= OPCOUNT)
        return 0;

    Tuple *t1 = j1;
    Tuple *t2 = j2;
    int sawBarrier = 0;
    int crossed2 = 0;
    int crossed1 = 0;
    int matches = 0;

    // Walk back from both jumps together, labels skipped, while the instructions match.
    for (;;) {
        t2 = t2->prev;
        for (t1 = t1->prev; kindOf(t1) == KIND_LABEL; t1 = t1->prev) {
            if (IS_EH_LABEL(t1))
                break;
            crossed1 = 1;
        }
        for (; kindOf(t2) == KIND_LABEL; t2 = t2->prev) {
            if (IS_EH_LABEL(t2))
                break;
            crossed2 = 1;
        }
        if (t1 == j2 || t2 == j1)
            break;
        if (!sawBarrier && (kindOf(t1) == KIND_CALL || (kindOf(t1) == KIND_BRANCH && !IS_UNCOND_BRANCH(t1)))) {
            sawBarrier = 1;
            if (crossed1 && crossed2) {
                FgRelocateLabelsForMerge(t1, j1, t2, j2, 0, 0);
                FgRemoveDeadRelocatedLabels();
                crossed1 = 0;
            }
        }
        if (matches && (kindOf(t1) == KIND_RETURN || (kindOf(t1) == KIND_BRANCH && IS_UNCOND_BRANCH(t1)) ||
                        kindOf(t1) == KIND_SWITCH))
            break;
        if ((t1->opcode == OPEXITGOTO || t2->opcode == OPEXITGOTO) && (State()->func->attr & 0x800000))
            break;
        if (checkSpecial && (t1->opcode == 0x7e || t1->opcode == 0x141 || t1->opcode == 0x81 ||
                             t1->opcode == 0x80 || t1->opcode == 0x82))
            sawSpecial = 1;
        if (!FgMdInstrsMatch(t1, t2))
            break;
        if (t1->kind == KIND_PRAGMA && t1->opcode == OPUSERLABEL)
            matches--;
        matches++;
    }

    if (sawSpecial && !sub_10178a20(j1, j2, matches))
        return 0;
    if (t1->kind == KIND_LABEL && IS_EH_LABEL(t1))
        return 0;
    if (t2->kind == KIND_LABEL && IS_EH_LABEL(t2))
        return 0;
    if (matches <= 0)
        return 0;

    if (State()->profileMode == 2)
        PogoFgFixMerge(t1->next, j1, t2, j2, 0);
    if (crossed1) {
        FgRelocateLabelsForMerge(t1, j1, t2, j2, 0, 1);
        FgRemoveDeadRelocatedLabels();
    }
    FgMergeInterferenceInfo(t1->next, j1->prev, t2->next, j2->prev, 0);
    Tuple *label = ((BranchTargetSym *)j1->src->sym)->label;
    Tuple *target = t2->next;
    if (target->kind != KIND_LABEL) {
        target = Tuple::MakeLabel(newlabel());
        Tuple::InsertBefore(label, target);
    }
    Tuple::MoveRangeBefore(label, t2->next, j2->prev);
    Tuple::RemoveRange(t1->next, j1);
    Tuple::ReplaceBranchTarget(j1, target, 0);
    Tuple::ReplaceBranchTarget(j2, target, 0);
    return 1;
}
