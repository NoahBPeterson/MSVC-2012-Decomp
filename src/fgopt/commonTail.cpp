// Common-tail merging of flow-graph blocks (fgopt.obj): two jumps to one label whose code before the jump is the
// same are made one copy; the other jump is retargeted to a label in front of the kept copy.
#include "decls.h"
#include "context.h"

// Tuple kinds of 17.00 (one below 14.00's numbering).
enum {
    KIND_CALL = 0x0e,
    KIND_RETURN = 0x0f,
    KIND_BRANCH = 0x11,
    KIND_SWITCH = 0x13,
};

enum {
    OPUSERLABEL = 0x59e,
    OPCBRANCH = 0x54d,       // a conditional branch whatever its condition
    OPEXITGOTO = 0x54e,      // a jump to the function's exit
    OPGOTO = 0x547,
    OPCOUNT = 0x4f5,         // ordinary opcodes are 1 .. OPCOUNT - 1
};

struct tagFUNC {
    char pad_0[0x5c];
    unsigned char flags5c;   // 0x5c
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

// Whether the two tuple chains, followed back through prev, end together within n steps. FgDoCommonTailMerge asks
// it of the two jumps when the matched tail holds one of the instructions it watches on x64. noinline: the original
// calls it (it is in another part of fgopt.obj).
// @ 0x10178a20 exact
__declspec(noinline) int __fastcall sub_10178a20(Tuple *a, Tuple *b, unsigned long n)
{
    unsigned long i = 0;
    while (a && b) {
        if (i > n)
            return 0;
        a = a->prev;
        b = b->prev;
        i++;
    }
    if (i > n || a || b)
        return 0;
    return 1;
}

// A conditional jump: a branch with condition setters, the generic conditional branch, or one of the machine's
// conditional jumps (the jmp forms inside that opcode range excluded).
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
#define IS_LABEL(t) ((t)->kind == KIND_LABEL || (t)->opcode == OPUSERLABEL)
static __forceinline int IS_EH_LABEL(Tuple *t)
{
    if (t->kind != KIND_LABEL)
        return 0;
    return ((LabelSym *)t->indirectSym)->isEHLabel;
}
// The size limit: 20 bytes when optimizing for speed, 2 for size.
static __forceinline int LIMIT()
{
    int *flag = &tlsContext.favorSpeed;
    __assume(flag != 0);
    return *flag ? 20 : 2;
}

// @ 0x100b4e10 forced 0,5,6,10,11,12,16,17,18,36,37,38,51,52,53,1,2,7,8,9,13,14,15,19,20,21,22,23,26,27,28,31,32,48,49,50,73,58,95,62,67,68,71,72,33,39,40,41,55,3,4,74,75,76,77,106,69,103,104,105,142,143,144,70,78,59,60,61,94~,56,57,82,83,84,135,79,80,81,118,119,85,86,87,88,99,100,101,102,89,90,91,92,93,139,96,97,98,140,141,65,66,29,30,44,45,24,25,42,43,107,108,109,111,112,113,114,115,117,110,127,128,129,116,120,121,133,123,124,130,131,132,136,137,138,125,126,34,35,63,64,122/145,146,147,148,149,150,151,152,153,154,155,156,157,158,46,47,54,134,159,160,161,162,163,164,165,166,167,168,169,170,171,172,173,174,175; frame align pad; conv ?csize@@YIHPAUtagFUNC@@PAVTuple@@@Z dead=0; speed off; counts entry=1000000 bi@381.0=0:0:0 fill L38#1=1/0 L45#1=1/0 L50#6=1/0 L59#6=1/0 L84#4=1/0 L142#4=1/0 L126#1=1/0 L133#1=1/0 L138#1=1/0; reg _p$1#1 ecx; reg _c1$1 edi; reg _matches$1#1 ecx; cse L109#6 off; swap 226; swap 227
// csize's first argument is dropped by the whole-program link (the original never loads ecx for it).
int __fastcall FgDoCommonTailMerge(tagFUNC *f, Tuple *j1, Tuple *j2, unsigned long pass, int *swappedOut)
{
    int swapped = 0;         // 1: J1's walk passed the jumps' label; 2: J2's did
    int sawSpecial = 0;
    int checkSpecial;
    Tuple *label, *t1, *t2;
    Tuple *whole1, *whole2;  // where the walk stopped at an unconditional transfer: merge there at any size
    int sawBarrier, crossed1, crossed2;
    unsigned long matches;
    int size;
    int swap;

    checkSpecial = tlsContext.optimizing && !FWvmSafe && tlsContext.favorSpeed && !(f->attr & 0x4000000) && !(f->attr2 & 0x60100) &&
                   !(f->attr & 0xa81800) && !(f->flags5c & 1) && tlsContext.profileMode != 1 && !(f->attr2 & 0x2000000) &&
                   f->field_ac;

    if ((j1->flags & 8) || (j2->flags & 8) || !((unsigned long)j1->opcode > 0) ||
        (unsigned long)j1->opcode >= OPCOUNT || !((unsigned long)j2->opcode > 0) ||
        (unsigned long)j2->opcode >= OPCOUNT)
        return 0;

    label = ((BranchTargetSym *)j1->src->sym)->label;
    t1 = j1;
    t2 = j2;
    sawBarrier = 0;
    whole2 = nullptr;
    whole1 = nullptr;
    crossed2 = 0;
    crossed1 = 0;
    matches = 0;

    // Walk back from both jumps together, labels skipped, while the instructions match.
    for (;;) {
        t2 = t2->prev;
        for (t1 = t1->prev; IS_LABEL(t1); t1 = t1->prev) {
            crossed1 = 1;
            if (IS_EH_LABEL(t1))
                break;
            if (t1 == label)
                swapped = 1;
        }
        for (; IS_LABEL(t2); t2 = t2->prev) {
            crossed2 = 1;
            if (IS_EH_LABEL(t2))
                break;
            if (t1 == label)
                swapped = 2;
        }
        if (t1 == j2 || t2 == j1)
            break;
        if (!sawBarrier && (t1->kind == KIND_CALL || (t1->kind == KIND_BRANCH && !IS_UNCOND_BRANCH(t1)))) {
            sawBarrier = 1;
            if (crossed1 && crossed2) {
                FgRelocateLabelsForMerge(t1, j1, t2, j2, pass, 0);
                FgRemoveDeadRelocatedLabels();
                crossed1 = 0;
            }
        }
        if (matches && (t1->kind == KIND_RETURN || (t1->kind == KIND_BRANCH && IS_UNCOND_BRANCH(t1)) ||
                        t1->kind == KIND_SWITCH)) {
            whole1 = t1;
            whole2 = t2;
            break;
        }
        if ((t1->opcode == OPEXITGOTO || t2->opcode == OPEXITGOTO) && (f->attr & 0x800000))
            break;
        if (checkSpecial && (t1->opcode == 0x7e || t1->opcode == 0x141 || t1->opcode == 0x81 ||
                             t1->opcode == 0x80 || t1->opcode == 0x82))
            sawSpecial = 1;
        if (!FgMdInstrsMatch(t1, t2))
            break;
        matches++;
    }

    if (sawSpecial && !sub_10178a20(j1, j2, matches))
        return 0;
    if (IS_EH_LABEL(t1) || IS_EH_LABEL(t2))
        return 0;
    *swappedOut = 0;
    if (!matches)
        return 0;

    if (matches == 1 && tlsContext.favorSpeed) {
        Tuple *p = Tuple::FindPrevInstr(j1);
        if (p->kind == KIND_BRANCH && !IS_UNCOND_BRANCH(p))
            return 0;
    }

    swap = 0;
    if (swapped != 1 && (!tlsContext.favorSpeed || FgTailMergeWithoutCheck(t1, j1))) {
    } else if (swapped != 2 && FgTailMergeWithoutCheck(t2, j2)) {
        swap = 1;
    } else {
        // The size rule: the matched bytes up to and with J1, plus what earlier merges into this label saved.
        size = 0;
        for (Tuple *p = t1->next; size < LIMIT(); p = p->next) {
            if (p->flags & TUPLE_IS_INSTR)
                size += csize(f, p);
            if (p == j1)
                break;
        }
        unsigned short c1 = j1->rangeNumber, c2 = j2->rangeNumber;
        size += c1 > c2 ? c1 : c2;
        if (size <= LIMIT()) {
            if (!whole1)
                return 0;
            t2 = whole2;
            t1 = whole1;
        }
        j2->rangeNumber = (unsigned short)(size + c2 < LIMIT() ? size + c2 : LIMIT());
        if (swapped == 1)
            swap = 1;
    }

    if (swap) {
        // J2's copy goes: the roles change sides.
        *swappedOut = 1;
        Tuple *t = t1;
        t1 = t2;
        t2 = t;
        t = j1;
        j1 = j2;
        j2 = t;
        crossed1 = crossed2;
    }

    if (tlsContext.profileMode == 2)
        PogoFgFixMerge(t1->next, j1, t2, j2, 0);
    if (crossed1) {
        FgRelocateLabelsForMerge(t1, j1, t2, j2, pass, 1);
        FgRemoveDeadRelocatedLabels();
    }
    FgMergeInterferenceInfo(t1->next, j1->prev, t2->next, j2->prev, 0);
    if (tlsContext.tls_1077c && !Tuple::FindAnAdjacentLabel(t2))
        PogoOptExtendCodesegAfterTuple(t2);
    Tuple *target = Tuple::FindOrMakeAnAdjacentLabel(t2);
    Tuple::ReplaceBranchTarget(j1, target, 0);
    Tuple::RemoveRange(t1->next, j1);
    if (j1->opcode == OPEXITGOTO && kindOf(j2->prev) != KIND_RETURN) {
        j1->opcode = MapOpcode(OPGOTO);
        tlsContext.exitGotosChanged = 1;
    }
    if ((t1->kind == KIND_BRANCH && IS_UNCOND_BRANCH(t1)) || t1->kind == KIND_SWITCH)
        FgRemoveDeadCodeAfterBranchOrReturn(f, t1);
    return 1;
}
