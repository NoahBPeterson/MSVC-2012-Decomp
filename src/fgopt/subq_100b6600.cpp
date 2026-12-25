// build: ltcg /O2
// FgFlowOpts: one walk over the blocks of a function. A branch that only leads to the next block goes, a conditional
// branch around a jump is turned round, neighbouring labels become one, unused labels go, and a block that only the one
// before it enters is joined to it. Returns whether anything changed.
class Tuple;
struct tagBLOCK;
struct tagGRAPHNODE {};
struct tagGRAPHEDGE {};
struct tagGRAPH {};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char storage;          // 0x34
    signed char labelKind;          // 0x35
    char field_36;
    Tuple *label;                   // 0x37
    int field_3b;
    int refs;                       // 0x3f
    int field_43;
    unsigned short nonBranch : 1;   // 0x47: referenced by something that is not a branch
    unsigned short field_47_1 : 15;
};
#pragma pack(pop)
struct PragmaData {
    int field_0;
    int code;                       // 0x04
};
struct BranchCounts {
    char field_0[0x28];
    __int64 taken;                  // 0x28
};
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
    union {
        PragmaData *pragma;         // 0x28
        BranchCounts *counts;
    };
    tagSYMBOL *labelSym;            // 0x2c
    Tuple *src;                     // 0x30, for a label the list of its references
    Tuple *dst;                     // 0x34
    int field_38;
    Tuple *condSetterList;          // 0x3c
    static int HasBranchLabel(Tuple *);
    static Tuple *FindNextInstr(Tuple *);
    static Tuple *FindPrevInstr(Tuple *);
    static Tuple *FindPrevOpcodeBB(Tuple *, unsigned long);
    static Tuple *FindNextOpcodeBB(Tuple *, unsigned long);
    static void RemoveSwitch(Tuple *);
    static void RemoveLabel(Tuple *);
    static void Unlink(Tuple *);
    static void Free(Tuple *);
};
struct tagLOOP {
    char field_0[8];
    tagLOOP *parent;                // 0x08
    char field_c[8];
    tagBLOCK *head;                 // 0x14
    tagBLOCK *last;                 // 0x18
};
struct tagARC : tagGRAPHEDGE {
    tagARC *next;                   // 0x00
    tagARC *nextIncoming;           // 0x04
    tagBLOCK *from;                 // 0x08
    tagBLOCK *to;                   // 0x0c
};
struct tagBLOCK : tagGRAPHNODE {
    tagBLOCK *next;                 // 0x00
    tagBLOCK *prev;                 // 0x04
    tagARC *incoming;               // 0x08
    tagARC *outgoing;               // 0x0c
    char field_10[8];
    unsigned flags;                 // 0x18
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
    char field_24[0x88];
    tagLOOP *loop;                  // 0xac
    char field_b0[0x20];
    __int64 count;                  // 0xd0
};
struct tagFLOWGRAPH : tagGRAPH {
    tagBLOCK *first;                // 0x00
    tagBLOCK *last;                 // 0x04
};
struct tagFUNC {
    int field_0[2];
    tagFLOWGRAPH *graph;            // 0x08
};
struct FlowState {
    char field_0[0xdca0];
    int keepOneSpecialLabel;        // 0xdca0
    char field_dca4[0x2a90];
    int profileMode;                // 0x10734: 1: the profile is being collected, 2: it is used
    char field_10738[8];
    int field_10740;
};
// The thread's block, defined whole: the link of this one file then gives its members their offsets in the original.
struct ThreadBlock {
    char field_0[8];
    FlowState flow;                 // 0x08
};
__declspec(thread) ThreadBlock tls_0;
// Its address is known outside of this file, so that a store there can change a tuple.
ThreadBlock *ThreadState() { return &tls_0; }

tagGRAPHEDGE *GrFindEdge(tagGRAPHNODE *, tagGRAPHNODE *);
void GrDeleteEdge(tagGRAPH *, tagGRAPHEDGE *);
void PogoTupCondToUncondBranch(Tuple *, int);
void FgRemoveBranch(Tuple *);
tagARC *FgAddArc(tagFUNC *, tagBLOCK *, tagBLOCK *);
void FgRemoveDeadCodeBeforeBranch(Tuple *);
tagBLOCK *FgJumpInvert(tagBLOCK *, tagFUNC *);
void FgCoalesceLabelGroupBlks(Tuple *, Tuple *, Tuple *, tagFUNC *);
void FgMergeBlock(tagFUNC *, tagBLOCK *, tagBLOCK *);

enum { TUPLE_IS_INSTR = 1, KIND_PRAGMA = 0x14, KIND_LINE = 0x16, KIND_BLOCK = 0x19, KIND_LABEL = 0x1a };

static __forceinline FlowState *State()
{
    FlowState *state = &tls_0.flow;
    __assume(state != 0);
    return state;
}
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind < 256);
    return kind;
}
// The first and the last tuple of a block that are its own: a marker stands in front of them and one behind.
static __forceinline Tuple *Head(tagBLOCK *block)
{
    Tuple *t = block->first->next;
    __assume(block != 0);
    return t;
}
// The marker tuple in front of a block. Spelled apart from Head: the original reads it again at these places.
static __forceinline Tuple *FirstOf(tagBLOCK *block)
{
    Tuple *t = block->first;
    __assume(t != 0);
    return t;
}
// The code of a pragma, read again at each question.
static __forceinline int CodeOf(PragmaData *pragma)
{
    __assume(pragma != 0);
    return pragma->code;
}
// The label a block starts with, each time read again from the block.
static __forceinline Tuple *FirstLabel(tagBLOCK *block)
{
    Tuple *first = block->first;
    Tuple *label = first->next;
    __assume(first != 0 && label != 0);
    return label;
}
template <int Site> static __forceinline bool IsMachineJump(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}
// A plain jump: no condition, and an opcode that only transfers control.
// Site tells the copies in line apart: each has its own counts.
template <int Site> static __forceinline bool IsJump(Tuple *t)
{
    if (t->condSetterList)
        return false;
    unsigned op = t->opcode;
    return op != 0x54d && (op <= 0x5bb || IsMachineJump<Site>(op));
}
static __forceinline Tuple *NextLabelOrInstr(Tuple *t)
{
    for (; t; t = t->next) {
        if ((t->flags & TUPLE_IS_INSTR) || t->kind == KIND_LABEL)
            return t;
        if (t->kind == KIND_BLOCK)
            return 0;
    }
    return 0;
}
template <int Site> static __forceinline bool StartsLoop(tagBLOCK *block)
{
    tagLOOP *loop = block->loop;
    return loop && loop->head == block;
}
static __forceinline int NonBranch(tagSYMBOL *sym)
{
    int v = sym->nonBranch;
    __assume(sym != 0);
    return v;
}
static __forceinline signed char LabelKind(tagSYMBOL *sym)
{
    signed char kind = sym->labelKind;
    __assume(sym != 0);
    return kind;
}
static __forceinline bool IsSpecialLabel(tagSYMBOL *sym)
{
    int kind = LabelKind(sym);
    switch (kind) {
    case 0: case 5: case 6: case 7: case 0xc: case 0x5a:
        return true;
    }
    return false;
}
// Nothing but line numbers and the like behind the label.
static __forceinline bool OnlyLabel(Tuple *label, tagBLOCK *block)
{
    for (Tuple *t = label->next; t != block->last; t = t->next) {
        if (t->kind != KIND_LINE || t->opcode == 0x597)
            return false;
    }
    return true;
}
// The borders of exception regions and other instructions that keep a block apart.
template <int Site> static __forceinline bool HasRegionBorder(tagBLOCK *block)
{
    for (Tuple *t = block->first->next; t != block->last; t = t->next) {
        switch (t->opcode) {
        case 0x548: case 0x54a: case 0x551: case 0x56d: case 0x56e: case 0x56f: case 0x570: case 0x571: case 0x572:
        case 0x573: case 0x575: case 0x57d: case 0x57e: case 0x586: case 0x587: case 0x589:
            return true;
        }
    }
    return false;
}
template <int Site> static __forceinline bool IsPragma(Tuple *t, int code)
{
    return t && KindOf(t) == KIND_PRAGMA && t->opcode == 0x58f && t->pragma->code == code;
}

// The bodies of splice.cpp and queries.cpp: the link sees which registers they leave alone.
__declspec(noinline) void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}
__declspec(noinline) Tuple *Tuple::FindPrevOpcodeBB(Tuple *t, unsigned long opcode)
{
    for (t = t->prev; t; t = t->prev) {
        if (t->opcode == opcode)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
    }
    return 0;
}

__declspec(noinline) Tuple *Tuple::FindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if (t->flags & TUPLE_IS_INSTR)
            return t;
    return 0;
}
__declspec(noinline) Tuple *Tuple::FindPrevInstr(Tuple *t)
{
    for (t = t->prev; t; t = t->prev)
        if (t->flags & TUPLE_IS_INSTR)
            return t;
    return 0;
}

// All arcs of a block lead to the next one: the jump or the switch at its end is not needed. False if it must stay.
static __forceinline bool RemoveTransfer(tagBLOCK *block, tagBLOCK *next, tagFUNC *func)
{
    Tuple *last = block->last->prev;
    if (last->kind == 0x11 && !(last->flags & 8)) {
        if (!IsJump<1>(last)) {
            GrDeleteEdge(func->graph, block->outgoing);
            if (State()->profileMode == 1)
                PogoTupCondToUncondBranch(last, 1);
        }
        FgRemoveBranch(last);
        return true;
    }
    if (last->kind == 0x13 && last->opcode != 0x551) {
        tagGRAPHEDGE *edge;
        while ((edge = GrFindEdge(block, next)) != 0)
            GrDeleteEdge(func->graph, edge);
        FgAddArc(func, block, next);
        FgRemoveDeadCodeBeforeBranch(last);
        Tuple::RemoveSwitch(last);
        return true;
    }
    return false;
}


// @ 0x100b6600 forced 0,1,2,3,4,9,10,11,13,14,15,16,17,18,20,21,22,36,37,38,94,39,40,41,42,43,44,45,46,47,48,70,84,85,86,49,71,72,73,88,89,50,51,23,64,24,25,27,28,29,30,31,33,34,35,92,93,80,81,52,53,54,55,56,57,58,59,60,61,62,5,6,8,126,127,128,129,95,96,63~,12,131,26~,19,74,75,90,91,147,148,116,117,82,83,7,65,66,67,68,102,103,104,105,106,107,108,109,110,111,112,87,97,98,99,100,78,79,101,32,113,114,115,76,77,130,69,118/119,120,121,122,123,124,125,132,133,134,135,136,137,138,139,140,141,142,143,144,145,146,149,150,151,152,153,154,155,156,157,158,159,160,161,162,163,164,165; lines docs/forced/100b6600.txt
int FgFlowOpts(tagFUNC *func)
{
    int changed = 0;
    tagBLOCK *block = func->graph->first->next;
    // After a change the same block is looked at again, without a new test for the end of the list: a loop without a
    // test in front.
    if (block) for (;;) {
        tagBLOCK *next = block->next;
        if (next && block->outgoing) {
            tagARC *arc = block->outgoing;
            while (arc && arc->to == next)
                arc = arc->next;
            if (!arc && RemoveTransfer(block, next, func)) {
                changed = 1;
                continue;
            }
        }

        Tuple *last = block->last->prev;
        if (next && last->kind == 0x11 && !IsJump<2>(last) && KindOf(last->src) == 4 && last->src->sym->storage == 3
            && last->src->sym->label && !(last->flags & 8)) {
            Tuple *jump = NextLabelOrInstr(next->first->next);
            if (jump && jump->kind == 0x11 && IsJump<3>(jump) && Tuple::HasBranchLabel(jump) && !(jump->flags & 8)
                && (block->outgoing->to == next->next || block->outgoing->next->to == next->next)
                && jump->src->sym != last->src->sym) {
                tagLOOP *loop = next->loop;
                if (loop && next == loop->last && block->loop == loop) {
                    block->loop->last = block;
                    next->loop = block->loop->parent;
                }
                FgJumpInvert(block, func);
                if (State()->profileMode == 2)
                    next->count = last->counts->taken;
                changed = 1;
                continue;
            }
        }

        // The labels of this block and of the blocks after it that hold nothing else; one of them may be special.
        tagBLOCK *special = block;
        int haveSpecial = 0;
        tagBLOCK *lastLabel = block, *b = block;
        do {
            Tuple *label = b->first->next;
            if (label->kind != KIND_LABEL || StartsLoop<1>(b))
                break;
            tagBLOCK *after = b->next;
            if (after && StartsLoop<2>(after))
                break;
            tagSYMBOL *sym = label->labelSym;
            if (NonBranch(sym) || tls_0.flow.profileMode && label->field_38
                || IsSpecialLabel(sym) && tls_0.flow.keepOneSpecialLabel) {
                if (haveSpecial)
                    break;
                haveSpecial = 1;
                special = b;
            }
            if (NonBranch(sym))
                special = b;
            lastLabel = b;
            if (!OnlyLabel(label, b))
                break;
            b = b->next;
        } while (b);
        if (lastLabel != block) {
            FgCoalesceLabelGroupBlks(FirstLabel(block), FirstLabel(lastLabel), FirstLabel(special), func);
            if (block->prev)
                block = block->prev;
            changed = 1;
            continue;
        }

        if (KindOf(FirstOf(block)->next) == KIND_LABEL) {
            Tuple *label = Head(block);
            Tuple *ref = label->src;
            if (ref && ref->user && !ref->next && ref->user == label->prev && ref->user->opcode == 0x547) {
                Tuple *jump = ref->user;
                Tuple::Unlink(jump);
                Tuple::Free(jump);
            }
            if (!(tls_0.flow.profileMode == 2 && tls_0.flow.field_10740
                  && (IsPragma<1>(Tuple::FindPrevInstr(label), 0xf) || IsPragma<2>(Tuple::FindNextInstr(label), 0x10)))
                && label->labelSym->refs == 0 && !NonBranch(label->labelSym)) {
                Tuple::RemoveLabel(label);
                if (block->prev)
                    block = block->prev;
                changed = 1;
                continue;
            }
        }

        if (!next || !StartsLoop<3>(next)) {
            if (FirstOf(block)->next == block->last) {
                if (!(block->flags & 0x10000000)) {
                    FgMergeBlock(func, block, next);
                    if (block->prev)
                        block = block->prev;
                    changed = 1;
                    continue;
                }
            } else if (!HasRegionBorder<1>(block) && next && !HasRegionBorder<2>(next) && block != func->graph->first
                       && next != func->graph->last && KindOf(FirstOf(next)->next) != KIND_LABEL && next->incoming
                       && block == next->incoming->from && !block->outgoing->next) {
                int inside = 0;
                Tuple *before = Tuple::FindPrevOpcodeBB(block->last, 0x58f);
                if (before)
                    inside = before->pragma->code == 0xf;
                Tuple *behind = Tuple::FindNextOpcodeBB(FirstOf(next), 0x58f);
                if (behind ? !inside && CodeOf(behind->pragma) != 0x10 && CodeOf(behind->pragma) != 5 : !inside) {
                    FgMergeBlock(func, block, next);
                    changed = 1;
                }
            }
        }
        if (!(block = next))
            break;
    }
    return changed;
}

// Invented: a second caller, so that c2 does not take 0x58f for the only opcode ever searched and leave the argument out.
Tuple *PrevOpcodeInBlock(Tuple *t, unsigned long opcode)
{
    return Tuple::FindPrevOpcodeBB(t, opcode);
}
