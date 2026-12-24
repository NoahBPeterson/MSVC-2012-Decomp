// One pass of the flow optimisations that run early and late: the label at the head of each block and the branch at
// its end. A block that changed is looked at again.
struct tagSYMBOL;
class Tuple;
class BottomUpInformation {
public:
    bool get_ipIsNoReturn();
};
struct tagFUNCINFO { char field_0[0x50]; BottomUpInformation bottomUp; };
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                 // 0x20
    char field_24[0x10];
    unsigned char storage;          // 0x34
    char field_35[2];
    Tuple *label;                   // 0x37
    unsigned field_3b_0 : 15;       // 0x3b
    unsigned hasInfo : 1;
    unsigned field_3b_16 : 16;
    int refs;                       // 0x3f
    int field_43;
    unsigned short nonBranch : 1;   // 0x47
    unsigned short field_47_1 : 15;
    char field_49[0xf];
    tagFUNCINFO *info;              // 0x58
};
#pragma pack(pop)
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
};
struct FlowGraph { tagBLOCK *head; tagBLOCK *tail; };
struct tagFUNC { int field_0[2]; FlowGraph *graph; };
class Tuple {
public:
    void *field_0;
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;
    unsigned char condition;
    Tuple *user;                    // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    tagBLOCK *block;                // 0x1c
    int line;
    tagSYMBOL *sym;                 // 0x24
    int field_28;
    tagSYMBOL *labelSym;            // 0x2c
    Tuple *src;                     // 0x30, for a label the list of its references
    Tuple *dst;                     // 0x34
    int field_38;
    Tuple *condSetterList;          // 0x3c
    static int HasBranchLabel(Tuple *);
    static Tuple *FindNextInstr(Tuple *);
    static Tuple *FindPrevInstr(Tuple *);
    static void MoveBefore(Tuple *, Tuple *);
    static void RemoveBranch(Tuple *);
    static tagSYMBOL *GetCallFeSym(Tuple *);
};
struct FlowState { char field_0[0xdcec]; int field_dcec; };
extern __declspec(thread) FlowState tls_8;
extern int FWvmSafe;
unsigned FgRemoveDeadCodeAfterBranchOrReturn(tagFUNC *, Tuple *);
int FgCantCoalesceLabel(Tuple *);
unsigned char FgRemoveLabelIfUnused(Tuple *);
int FgTransferLabelRefs(Tuple *, Tuple *);
int FgRemoveJumpToNextInstr(Tuple *, Tuple **);
int FgRemoveChainCondUncondBranches(Tuple *);
int FgFixInvertedBranches(Tuple *);
#include "accessors.h"
CHECKED_READ(info)

static __forceinline FlowState *State()
{
    FlowState *state = &tls_8;
    __assume(state != 0);
    return state;
}
// A plain jump: no condition, and an opcode that only transfers control.
static __forceinline bool IsJump(Tuple *t)
{
    if (t->condSetterList)
        return false;
    unsigned op = t->opcode;
    return op != 0x54d && (op <= 0x5bb || op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af);
}
static __forceinline bool AnyFixedReference(Tuple *ref)
{
    for (; ref; ref = ref->next)
        if (ref->user->flags & 8)
            return true;
    return false;
}
static __forceinline unsigned HasInfo(tagSYMBOL *sym)
{
    unsigned v = sym->hasInfo;
    __assume(sym != 0);
    return v;
}
// True for a function whose own information says that it never returns.
static __forceinline bool KnownNoReturn(tagSYMBOL *sym)
{
    return (sym->flags & 0x80) || sym->storage == 4 && HasInfo(sym) && Read_info(sym)->bottomUp.get_ipIsNoReturn();
}

// @ 0x100b2f40 open
unsigned FgDoEarlyLateFlowOptsOnce(tagFUNC *func)
{
    unsigned total = 0;
    tagBLOCK *next;
    for (tagBLOCK *block = func->graph->head->next; block; block = next) {
        unsigned changed = 0;
        next = block->next;
        Tuple *label = block->first->next;
        if (label->kind == 0x1a) {
            if (!FgCantCoalesceLabel(label) && FgRemoveLabelIfUnused(label))
                changed++;
            else {
                Tuple *refs = label->src;
                if (refs) {
                    Tuple *jump = Tuple::FindNextInstr(label);
                    if (jump && jump->kind == 0x11 && IsJump(jump) && Tuple::HasBranchLabel(jump)
                        && jump->src->sym->label != label && !(jump->flags & 8) && !AnyFixedReference(refs)) {
                        if (label->labelSym->nonBranch) {
                            if (!FgCantCoalesceLabel(jump->src->sym->label)) {
                                Tuple::MoveBefore(jump->src->sym->label, label);
                                FgTransferLabelRefs(jump->src->sym->label, label);
                                changed++;
                            }
                        } else {
                            if (FgTransferLabelRefs(label, jump->src->sym->label)) {
                                Tuple *call = Tuple::FindPrevInstr(jump);
                                if (call && call->kind == 0xe) {
                                    tagSYMBOL *callee = Tuple::GetCallFeSym(call);
                                    if (callee && KnownNoReturn(callee))
                                        Tuple::RemoveBranch(jump);
                                }
                            }
                            changed++;
                        }
                    }
                }
            }
        }
        Tuple *last = block->last->prev;
        switch (last->kind) {
        case 0x11:
            if (IsJump(last) && FgRemoveDeadCodeAfterBranchOrReturn(func, last))
                changed++;
            else if (Tuple::HasBranchLabel(last) && !(last->flags & 8)) {
                if (FgRemoveJumpToNextInstr(last, 0))
                    changed++;
                else if (State()->field_dcec && !FWvmSafe && !IsJump(last)) {
                    if (FgRemoveChainCondUncondBranches(last))
                        changed++;
                    else if (FgFixInvertedBranches(last))
                        changed++;
                }
            }
            break;
        case 0x13:
            if (FgRemoveDeadCodeAfterBranchOrReturn(func, last))
                changed++;
            break;
        }
        if (changed) {
            total += changed;
            next = block;
        }
    }
    return total;
}
