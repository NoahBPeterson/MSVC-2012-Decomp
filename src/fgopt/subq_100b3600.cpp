// build: ltcg /O2
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// FgDoLateFlowOptsOnce: one walk over the instructions of a function: jumps to the next instruction go, neighbouring
// labels become one, unused ones go, code nothing reaches goes, compares are joined, and code that the two sides of a
// jump have in common is merged, as far as merge allows. After a change the walk goes back to the label or branch
// before it. Returns whether anything changed.
class Tuple;
struct tagSYM;
struct tagFGDAGGRAPH;
struct tagBLOCK;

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
    unsigned short line, field_22;
    tagSYMBOL *sym;                 // 0x24
    union {
        PragmaData *pragma;         // 0x28
        tagSYM *reg;
    };
    tagSYMBOL *labelSym;            // 0x2c
    Tuple *src;                     // 0x30, for a label the list of its references
    Tuple *dst;                     // 0x34
    int field_38;
    Tuple *condSetterList;          // 0x3c
    static int HasBranchLabel(Tuple *);
    static Tuple *FindNextInstr(Tuple *);
    static Tuple *FindPrevInstr(Tuple *);
    static Tuple *FindNextLabelOrInstr(Tuple *);
    static Tuple *FindPrevLabelOrInstr(Tuple *);
    static Tuple *PrevLabelOrBranch(Tuple *);
    static Tuple *FindSrcRegInterf(Tuple *, tagSYM *);
    static Tuple *FindDstRegInterf(Tuple *, tagSYM *);
    static void MoveBefore(Tuple *, Tuple *);
    static void MoveRangeBefore(Tuple *, Tuple *, Tuple *);
    static void FreeList(Tuple *);
    static void Remove(Tuple *, int);
    static void RemoveLabel(Tuple *);
    static void Unlink(Tuple *);
    static void Free(Tuple *);
};
struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    char field_4[0x18];
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
};
struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0x00
    tagBLOCK *last;                 // 0x04
};
struct tagFUNC {
    int field_0[2];
    tagFLOWGRAPH *graph;            // 0x08
    char field_c[0x3c];
    int firstLine;                  // 0x48
};
struct MdRegisters {
    char field_0[0x89e4];
    char conditionCodes[4];         // 0x89e4: the symbol of the flags register
};
// The thread's block, defined whole: the link of this one file then gives its members their offsets in the original.
struct ThreadBlock {
    char field_0[0xdca8];
    int keepOneSpecialLabel;        // 0xdca8
    int field_dcac;
    int sourceLine;                 // 0xdcb0
    int field_dcb4[2];
    int functionLine;               // 0xdcbc
    char field_dcc0[0x34];
    int field_dcf4;
    char field_dcf8[0x30];
    int field_dd28;
    char field_dd2c[0x2a10];
    int profileMode;                // 0x1073c: 1: the profile is being collected, 2: it is used
    char field_10740[8];
    int field_10748;
    char field_1074c[0xca8];
    MdRegisters *registers;         // 0x113f4
    char field_113f8[0xffc];
    int field_123f4;
};
__declspec(thread) ThreadBlock tls_0;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern const __int64 Opcode_dope[];
enum FG_MERGE_ENUM { FG_MERGE_NONE = 0, FG_MERGE_EPILOG = 1, FG_MERGE_ALL = 2 };

int FgAdjustJumpToExitGoto(Tuple *);
Tuple *FgRemoveRedundantJcc(Tuple *);
int FgFixInvertedBranches(Tuple *);
int FgFixJccToJcc(Tuple *);
unsigned FgRemoveDeadCodeAfterBranchOrReturn(tagFUNC *, Tuple *);
void FgRemoveDeadCodeBeforeBranch(Tuple *);
int FgTryHeadMerge(Tuple *, tagFGDAGGRAPH *, tagFGDAGGRAPH *, int *);
int FgTryTailMerge(Tuple *, tagFGDAGGRAPH *, tagFGDAGGRAPH *, int *);
int FgTryLoopInversion(tagFUNC *, Tuple *, tagFGDAGGRAPH *, tagFGDAGGRAPH *, int *);
int FgTryEpilogMerge(tagFUNC *, Tuple *, tagFGDAGGRAPH *, tagFGDAGGRAPH *, int *);
Tuple *FgFindCompare(Tuple *, Tuple *(*)(Tuple *));
int FgCompareMerge(Tuple *, Tuple *, Tuple **);
int FgTryCommonTailMerge(tagFUNC *, Tuple *);
int FgTryCommonHeadMerge(tagFUNC *, Tuple *);
Tuple *FgCrossJumpRemove(Tuple *);
void FgRemoveDeadRelocatedLabels();
void FgCoalesceLabel(Tuple *, Tuple *);
int FgTransferLabelRefs(Tuple *, Tuple *);
unsigned char FgCanRemoveLabel(Tuple *);
void PogoTupCondToUncondBranch(Tuple *, int);

enum { TUPLE_IS_INSTR = 1, KIND_PRAGMA = 0x14, KIND_LINE = 0x16, KIND_BLOCK = 0x19, KIND_LABEL = 0x1a };

static __forceinline bool IsMachineJump(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}
// A plain jump: no condition, and an opcode that only transfers control.
static __forceinline bool IsJump(Tuple *t)
{
    if (t->condSetterList)
        return false;
    unsigned op = t->opcode;
    return op != 0x54d && (op <= 0x5bb || IsMachineJump(op));
}
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind < 256);
    return kind;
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
    if (kind >= 0xd) {
        _ReadWriteBarrier();        // keeps the two comparisons of the range apart, as the original has them
        if (kind < 0x5a)
            return false;
    }
    switch (kind) {
    case 0: case 5: case 6: case 7: case 0xc: case 0x5a:
        return true;
    }
    return false;
}
static __forceinline bool IsPragma(Tuple *t, int code)
{
    return t && t->kind == KIND_PRAGMA && t->opcode == 0x58f && t->pragma->code == code;
}

// The body of splice.cpp: the link sees that it leaves ecx alone.
__declspec(noinline) void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}

static __forceinline Tuple *TargetLabel(Tuple *jump)
{
    return jump->src->sym->label;
}
// Line numbers and other notes that may stand between two labels.
static __forceinline bool IsNote(Tuple *t, unsigned char kind)
{
    if (kind != KIND_LINE)
        return false;
    if (t->opcode >= 0x598 && t->opcode < 0x59f)
        return true;
    switch (t->opcode) {
    case 0x595:
    case 0x597:
        if (tls_0.field_dd28)
            return false;
        break;
    case 0x59f:
        if (tls_0.profileMode == 2)
            return false;
        break;
    }
    return true;
}
static __forceinline int KindIn(Tuple *t, int kinds)
{
    int mask = (1 << t->kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline bool SetsConditionCodes(Tuple *t)
{
    return t && t->opcode && t->opcode < 0x4f5 && (Opcode_dope[t->opcode] & 0x80000000);
}
static __forceinline tagSYM *ConditionCodes()
{
    return (tagSYM *)tls_0.registers->conditionCodes;
}

// @ 0x100b3600 open 90% regalloc: the original keeps goBack in ebx, next in edi, t in esi and reloads the thread block into edx, and the frame is 0x28; ours has goBack in memory and 0x24. What decides it is the order of colouring: with counts from the measured profile, `prio _goBack$1 50` (before the thread block's address) puts goBack in ebx, and 93% with almost only leftovers. The source for that has one switch (t->kind), whose case 0xc the profile peels off in front; `if (op <= 0x31 && op >= 0x22) ... else switch (op) { 0x272.. }`; plain switches in the tests for notes and special labels; and Tuple::Remove without its unread second argument (conv dead=1). Without counts it has 87%, so it is not here. Still open with it: 0 for changed is in edx at the entry; the second loop over notes is followed by a second test of u for 0 (a barrier there gives it); the store of next comes after the second read of the line; the order of the compares with 0x627 and 0x71d (counts of the helper). Tried before: goBack only in the jump case, the end of the round in a function of its own, merge, changed or merged volatile, the search loop as do/while: no gain
int FgDoLateFlowOptsOnce(tagFUNC *func, FG_MERGE_ENUM merge, tagFGDAGGRAPH *ga, tagFGDAGGRAPH *gb, int *init)
{
    int changed = 0;
    Tuple *end = func->graph->last->last;
    Tuple *next, *merged;
    for (Tuple *t = func->graph->first->first->next; t != end; t = next) {
        next = merged = t->next;
        tls_0.functionLine = t->line;
        _ReadWriteBarrier();
        unsigned short line = t->line;
        if (line)
            tls_0.sourceLine = line + func->firstLine;
        int goBack = 0;
        if (t->kind == 0xc) {
            if (merge == FG_MERGE_ALL) {
                Tuple *compare = 0, *setter;
                unsigned op = t->opcode;
                if (op <= 0x31 && (_ReadWriteBarrier(), op >= 0x22))
                    compare = FgFindCompare(t, Tuple::FindPrevLabelOrInstr);
                else if (op >= 0x272) {
                    _ReadWriteBarrier();
                    switch (op) {
                    case 0x272: case 0x273: case 0x274: case 0x275: case 0x368: case 0x369: case 0x36e: case 0x36f:
                        setter = t;
                        // The first instruction behind it that uses or changes its result or the condition codes.
                        for (;;) {
                            t = Tuple::FindNextLabelOrInstr(t);
                            if (!t)
                                break;
                            if ((t->flags & TUPLE_IS_INSTR) && t->kind != 0xf
                                && !KindIn(t, 1 << 0x11 | 1 << 0x13)
                                && !Tuple::FindDstRegInterf(t, ConditionCodes())
                                && !Tuple::FindSrcRegInterf(t, setter->dst->reg)
                                && !Tuple::FindDstRegInterf(t, setter->dst->reg))
                                continue;
                            if (t->kind != KIND_LABEL || !FgCanRemoveLabel(t))
                                break;
                        }
                        if (t && (t->flags & TUPLE_IS_INSTR) && Tuple::FindSrcRegInterf(t, setter->dst->reg)
                            && !Tuple::FindDstRegInterf(t, setter->dst->reg)
                            && !Tuple::FindDstRegInterf(t, ConditionCodes()))
                            compare = setter;
                        break;
                    }
                }
                if (SetsConditionCodes(compare)) {
                    int done = FgCompareMerge(compare, t, &merged);
                    next = merged;
                    if (done)
                        goBack = 1;
                }
            }
        } else switch (t->kind) {
        case 0xc:       // tested above already; the original has it in the table of the switch too
            break;

        case 0xf:
            if (merge != FG_MERGE_ALL && !tls_0.field_123f4 || next->opcode == 0x54e)
                break;
        case 0x13:
            if (FgRemoveDeadCodeAfterBranchOrReturn(func, t)) {
                next = t;
                goBack = 1;
            }
            break;

        case 0x11:
            if (IsJump(t) && FgRemoveDeadCodeAfterBranchOrReturn(func, t)) {
                next = merged = t->next;
                goBack = 1;
            }
            if (t->src->kind == 4 && t->src->sym->storage == 3 && t->src->sym->label && !(t->flags & 8)) {
                int otherLabel = 0, sawNoop = 0, toNext = 0;
                Tuple *first = t->next, *u;
                for (u = first; u; u = u->next) {
                    if (!otherLabel && (u->opcode == 0x54e || u->opcode == 0x54c))
                        sawNoop = 1;
                    else if (u->flags & TUPLE_IS_INSTR)
                        break;
                    if (u->kind == KIND_LINE && u->opcode == 0x59f)
                        break;
                    if (u->kind == KIND_LABEL) {
                        if (u == TargetLabel(t)) {
                            toNext = 1;
                            break;
                        }
                        if (u->labelSym->refs)
                            otherLabel = 1;
                    }
                }
                if (toNext) {
                    if (tls_0.profileMode && !IsJump(t))
                        PogoTupCondToUncondBranch(t, 0);
                    if (!IsJump(t))
                        FgRemoveDeadCodeBeforeBranch(t);
                    Tuple::FreeList(t->condSetterList);
                    t->condSetterList = 0;
                    Tuple::Remove(t, 0);
                    if (sawNoop) {
                        while (first != u) {
                            Tuple *after = first->next;
                            if (first->opcode == 0x54e || first->opcode == 0x54c) {
                                if (next == first)
                                    next = next->next;
                                Tuple::Remove(first, 0);
                            }
                            first = after;
                        }
                    }
                    goBack = 1;
                } else if (FgAdjustJumpToExitGoto(t))
                    goBack = 1;
                else if (tls_0.field_dcf4 && !FWvmSafe.value) {
                    Tuple *at;
                    if (IsJump(t)) {
                        if (merge == FG_MERGE_ALL) {
                            if (FgTryTailMerge(t, ga, gb, init)) {
                                next = t;
                                goBack = 1;
                            } else if ((at = FgCrossJumpRemove(t)) != 0) {
                                next = at;
                                goBack = 1;
                            }
                        }
                    } else if ((at = FgRemoveRedundantJcc(t)) != 0) {
                        next = at;
                        goBack = 1;
                    } else if (FgFixInvertedBranches(t)) {
                        changed = 1;
                        next = t;
                        continue;
                    } else if (FgFixJccToJcc(t)) {
                        changed = 1;
                        next = t;
                        continue;
                    } else if (merge == FG_MERGE_ALL) {
                        if (FgTryHeadMerge(t, ga, gb, init) || FgTryLoopInversion(func, t, ga, gb, init))
                            goBack = 1;
                        else {
                            Tuple *compare = FgFindCompare(t, Tuple::FindPrevLabelOrInstr);
                            if (SetsConditionCodes(compare)) {
                                int done = FgCompareMerge(compare, t, &merged);
                                next = merged;
                                if (done)
                                    goBack = 1;
                            }
                        }
                    }
                }
            }
            break;

        case KIND_LABEL: {
            tagSYMBOL *sym = t->labelSym;
            Tuple *u;
            if (!NonBranch(sym) && !(tls_0.profileMode && t->field_38)
                && !(IsSpecialLabel(sym) && tls_0.keepOneSpecialLabel)) {
                Tuple *ref = t->src;
                if (ref && ref->user && !ref->next && ref->user == t->prev && ref->user->opcode == 0x547) {
                    Tuple *jump = ref->user;
                    Tuple::Unlink(jump);
                    Tuple::Free(jump);
                }
                if (!(tls_0.profileMode == 2 && tls_0.field_10748
                      && (IsPragma(Tuple::FindPrevInstr(t), 0xf) || IsPragma(Tuple::FindNextInstr(t), 0x10)))
                    && t->labelSym->refs == 0 && !NonBranch(t->labelSym)) {
                    Tuple::RemoveLabel(t);
                    next = next->prev;
                    changed = 1;
                    continue;
                }
                for (u = next; u && IsNote(u, KindOf(u)); u = u->next)
                    ;
                next = u;
                if (KindOf(u) == KIND_LABEL) {
                    sym = t->labelSym;
                    unsigned char labelKind = sym->labelKind;
                    if (labelKind != 0x5a && labelKind != 0 && !NonBranch(sym)) {
                        if (t != u->prev)
                            Tuple::MoveBefore(t, u);
                        FgCoalesceLabel(t, u);
                        changed = 1;
                        continue;
                    }
                }
                for (u = t->prev; u && IsNote(u, u->kind); u = u->prev)
                    ;
                if (u && u->kind == KIND_LABEL) {
                    if (t->labelSym->nonBranch) {
                        if (t != u->next)
                            Tuple::MoveRangeBefore(t->next, u->next, t->prev);
                        FgCoalesceLabel(u, t);
                    } else {
                        next = u;
                        FgCoalesceLabel(t, u);
                    }
                    changed = 1;
                    continue;
                }
            }
            if (tls_0.field_dcf4 && t->src) {
                Tuple *refs = t->src;
                for (u = t->next; u && !(u->flags & TUPLE_IS_INSTR); u = u->next)
                    ;
                if (u && u->kind == 0x11 && IsJump(u) && Tuple::HasBranchLabel(u) && TargetLabel(u) != t
                    && !(u->flags & 8)) {
                    // Past every reference that may move; what is left is one that may not.
                    while (refs && !(refs->user->flags & 8))
                        refs = refs->next;
                    if (!refs) {
                        if (NonBranch(t->labelSym)) {
                            Tuple::MoveBefore(TargetLabel(u), t);
                            if (TargetLabel(u) == next)
                                next = t;
                            FgTransferLabelRefs(TargetLabel(u), t);
                        } else
                            FgTransferLabelRefs(t, TargetLabel(u));
                        goBack = 1;
                        break;
                    }
                }
                if (merge == FG_MERGE_ALL) {
                    if (FgTryCommonTailMerge(func, t) || FgTryCommonHeadMerge(func, t)) {
                        next = t;
                        goBack = 1;
                    }
                } else if (merge == FG_MERGE_EPILOG) {
                    if (FgTryEpilogMerge(func, t, ga, gb, init)) {
                        next = t;
                        goBack = 1;
                    }
                }
            }
            break;
        }
        }
        if (goBack) {
            changed = 1;
            FgRemoveDeadRelocatedLabels();
            next = Tuple::PrevLabelOrBranch(next);
        }
    }
    return changed;
}
