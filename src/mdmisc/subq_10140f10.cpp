#include "tuple.h"

struct tagSYMBOL;

struct FlowNode { char pad_0[0x20]; Tuple *last; };
struct FlowGraph { char pad_0[4]; FlowNode *lastBlock; };
struct tagFUNC { char pad_0[8]; FlowGraph *flow; };

// The symbol of a label: the tuple it names.
#pragma pack(push, 1)
struct tagSYM { char pad_0[0x37]; Tuple *label; };
#pragma pack(pop)

struct RegisterTable { char pad_0[0x89e4]; char flags[4]; };
extern __declspec(thread) RegisterTable *tls_113f4;
extern __declspec(thread) tagFUNC *tls_dccc;            // the function being compiled

tagSYMBOL *__fastcall newlabel();
void __fastcall CCPChangeCC(Tuple *t, unsigned char cc);
unsigned char __fastcall FgLabelHasFallThrough(Tuple *label);
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);

static __forceinline tagSYM *FlagsRegister()
{
    return (tagSYM *)tls_113f4->flags;
}

static __forceinline int IsVMInstr(unsigned long opcode)
{
    return opcode >= 0x226 && (opcode <= 0x227 || opcode - 0x22b <= 5);
}

static __forceinline int IsMov(Tuple *t)
{
    return t->opcode == 0x13b || t->opcode == 0x7e || t->opcode == 0x114;
}

// A jcc of the target machine: 0x5bc to 0x71c, but for four.
static __forceinline int IsMachineJcc(unsigned long opcode)
{
    if (opcode <= 0x5bb)
        return 0;
    if (opcode >= 0x71d)
        return 0;
    return opcode != 0x627 && opcode != 0x63f && opcode != 0x6ae && opcode != 0x6af;
}

static __forceinline int IsCondBranch(Tuple *t)
{
    return t->kind == 0x11 && (t->field_3c || t->opcode == 0x54d || IsMachineJcc(t->opcode));
}

// Folds a VM instruction (0x226, 0x227, 0x22b to 0x230) that sets the flags into the branch that consumes them. After it
// come, with moves in between, the save of the flags (0x27a), a test of them (0x278), their restore (2) and the branch;
// the moves must not touch what those three write. The branch gets the opposite condition and goes in front of the
// restore: by moving the test to its target, or through a new label in the function's last block.
// (The first loop walks the destinations of the save itself, not those of the move; that is what the original does.)
// @ 0x10140f10 forced 0,3,4,5,2,1,6/7,8,9,10,11,12,13,14,15,16,17,23,24,25,26,27,34,35,36,37,38,39,40,41,42,43,44,45,46,53,54,55,56,57,58,59,60,18,20,21,19,22,28,30,31,32,29,33,47,49,50,51,52,48~,62,63,61,64; speed off; reg _restore$1#1 ebx; counts entry=1000 bi@9.0=0:0:0 bi@45.0=0:0:0 bi@69.0=0:0:0 bi@101.0=0:0:0 bi@49.0=0:0:0 bi@73.0=0:0:0 bi@105.0=0:0:0 fill L2#1=0/1
int __fastcall MdmOptimizeVMInstr(Tuple *instr)
{
    if (!IsVMInstr(instr->opcode))
        return 0;

    Tuple *save = instr->next;
    for (;;) {
        if (!(save->flags & 1))
            return 0;
        if (Tuple::FindSrcRegInterf(save, FlagsRegister()))
            break;
        if (Tuple::FindDstRegInterf(save, FlagsRegister()))
            return 0;
        save = save->next;
    }
    if (save->opcode != 0x27a)
        return 0;

    Tuple *test = save->next;
    while (IsMov(test)) {
        for (Tuple *dst = save->dst; dst; dst = dst->next)
            if (ItfPartialInterf(save->dst, dst))
                return 0;
        test = test->next;
    }
    if (test->opcode != 0x278)
        return 0;

    Tuple *restore = test->next;
    while (IsMov(restore)) {
        for (Tuple *dst = restore->dst; dst; dst = dst->next)
            if (ItfPartialInterf(save->dst, dst) || ItfPartialInterf(test->dst, dst))
                return 0;
        restore = restore->next;
    }
    if (restore->opcode != 2)
        return 0;

    Tuple *branch = restore->next;
    while (IsMov(branch)) {
        for (Tuple *src = branch->src; src; src = src->next)
            if (ItfPartialInterf(save->dst, src) || ItfPartialInterf(test->dst, src) ||
                ItfPartialInterf(restore->dst, src))
                return 0;
        branch = branch->next;
    }
    if (!IsCondBranch(branch))
        return 0;

    switch (branch->condition & 0x1f) {
    case 1:
        CCPChangeCC(branch, 8);
        Tuple::MoveAfter(branch, test);
        Tuple::MoveAfter(test, restore);
        break;
    case 2:
    case 4: {
        Tuple *target = branch->src->sym->label;
        if (!target)
            return 0;
        CCPChangeCC(branch, 9);
        if (!target->src->next && !FgLabelHasFallThrough(target)) {
            Tuple *at = target;
            do
                at = at->next;
            while (at->kind == KIND_LABEL);
            Tuple::MoveBefore(at, test);
            Tuple::MoveAfter(test, restore);
        } else {
            Tuple *last = Tuple::FindPrev(tls_dccc->flow->lastBlock->last, 0x18);
            Tuple *label = Tuple::MakeLabel(newlabel());
            Tuple::InsertBefore(last, label);
            Tuple::MoveAfter(label, test);
            Tuple::MoveAfter(test, restore);
            Tuple::MakeBranch(0x103, 0, target, 0, 0, Tuple::InsertAfter, restore);
            Tuple::ReplaceBranchTarget(branch, label, 0);
        }
        break;
    }
    default:
        return 0;
    }
    return 1;
}
