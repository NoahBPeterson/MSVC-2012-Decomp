// build: ltcg /O2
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
// Its address is known outside of this file, so that a store there can change a tuple.
ThreadBlock *ThreadState() { return &tls_0; }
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
    switch (kind) {
    case 0: case 5: case 6: case 7: case 0xc: case 0x5a:
        return true;
    }
    return false;
}
static __forceinline bool IsPragma(Tuple *t, int code)
{
    return t && KindOf(t) == KIND_PRAGMA && t->opcode == 0x58f && t->pragma->code == code;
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
    Tuple *src = jump->src;
    tagSYMBOL *sym = src->sym;
    __assume(src != 0);
    return sym->label;
}
// Line numbers and other notes that may stand between two labels.
template <int Site> static __forceinline bool IsNote(Tuple *t, unsigned char kind)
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

// The two walks as they are in dpcdbg/inline_exit.cpp and ehexcept/number_handlers.cpp: what they leave alone is known here.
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

static __forceinline tagSYM *Read_reg(Tuple *t)
{
    __assume(t != 0);
    return t->reg;
}

// Whether an instruction reads or writes the register that holds a result.
static __forceinline bool UsesOrChanges(Tuple *t, Tuple *result)
{
    return Tuple::FindSrcRegInterf(t, result->reg) || Tuple::FindDstRegInterf(t, result->reg);
}

// The instruction in front of a test, t, may set the flags for it: yes when the first instruction behind it that uses its
// result does nothing else to that or to the condition codes. t becomes that instruction. Returns the setter or 0.
static __forceinline Tuple *FindSetter(Tuple *&t)
{
    Tuple *setter = t;
    // The first instruction behind it that uses or changes its result or the condition codes.
    for (;;) {
        t = Tuple::FindNextLabelOrInstr(t);
        if (!t)
            break;
        if ((t->flags & TUPLE_IS_INSTR) && t->kind != 0xf
            && !KindIn(t, 1 << 0x11 | 1 << 0x13)
            && !Tuple::FindDstRegInterf(t, ConditionCodes())
            && !UsesOrChanges(t, setter->dst))
            continue;
        if (t->kind != KIND_LABEL || !FgCanRemoveLabel(t))
            break;
    }
    if (t && (t->flags & TUPLE_IS_INSTR) && Tuple::FindSrcRegInterf(t, Read_reg(setter->dst))
        && !Tuple::FindDstRegInterf(t, setter->dst->reg)
        && !Tuple::FindDstRegInterf(t, ConditionCodes()))
        return setter;
    return 0;
}

// @ 0x100b3600 forced 0,1,2,3,4,5,83,8,9,10,11,12,13,17,18,19,20,21,22,23,24,25,153,154,160,158,159,26,27,28,29,66,67,84,86,60,61,6,7,165,166,31,32,33,34,35,36,37,38,39,40,41,42,168,43,44,45,170,50,51,69,70,71,72,73,74,75,76,14,15,16,107,161,162,155,156,157,48,218,147,148,62,82,63,64,65,171,87,88,89,90,91,92,93,98,99,77,78,79,176,205,206,163,164,126,127,128,129,130,131,96,97,30,55,56,57,58,59,173,80,81,100,101,102,103,104,105,106,94,95,49,219,220,146,46,133,134,136,137,113,114,172,108,109,110,111,223,112,115,116,117,118,119,120,121,122,123,124,125,68,175,85,140,141,142,143,144,145,132,221,222,174,138,139,47,224,225,226,227,135~,52,53,54/203,204,207,208,209,210,211,212,213,214,215,216,217,167~,169~,228,229,230,231,232,233,234,235,236,237,238,239,240,241,177,178,179,180,181,182,183,184,185,186,187,188,189,190,191,192,193,194,195,196,149,150,151,152,197,198,199,200,201,202,242,243,244,245,246,247,248,249,250,251,252,253,254,255,256,257; lines docs/forced/100b3600.txt
int FgDoLateFlowOptsOnce(tagFUNC *func, FG_MERGE_ENUM merge, tagFGDAGGRAPH *ga, tagFGDAGGRAPH *gb, int *init)
{
    int changed = 0;
    Tuple *end = func->graph->last->last;
    Tuple *next, *merged;
    for (Tuple *t = func->graph->first->first->next; t != end; t = next) {
        next = t->next;
        tls_0.functionLine = t->line;
        unsigned short line = t->line;
        merged = next;
        if (line)
            tls_0.sourceLine = line + func->firstLine;
        int goBack = 0;
        switch (t->kind) {
        case 0xc:
            if (merge == FG_MERGE_ALL) {
                Tuple *compare = 0;
                unsigned op = t->opcode;
                if (op <= 0x31 && op >= 0x22)
                    compare = FgFindCompare(t, Tuple::FindPrevLabelOrInstr);
                else {
                    switch ((unsigned)t->opcode) {
                    case 0x272: case 0x273: case 0x274: case 0x275: case 0x368: case 0x369: case 0x36e: case 0x36f:
                        compare = FindSetter(t);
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
            if (IsJump<1>(t) && FgRemoveDeadCodeAfterBranchOrReturn(func, t)) {
                goBack = 1;
                next = merged = t->next;
            }
            if (KindOf(t->src) == 4 && t->src->sym->storage == 3 && t->src->sym->label && !(t->flags & 8)) {
                int otherLabel = 0, sawNoop = 0, toNext = 0;
                Tuple *first = t->next, *u;
                for (u = t->next; u; u = u->next) {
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
                    if (tls_0.profileMode && !IsJump<2>(t))
                        PogoTupCondToUncondBranch(t, 0);
                    if (!IsJump<3>(t))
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
                    if (IsJump<4>(t)) {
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
                for (u = next; u && IsNote<1>(u, KindOf(u)); u = u->next)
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
                Tuple *before = t->prev;
                while (before && IsNote<2>(before, before->kind))
                    before = before->prev;
                u = before;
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
                if (u && u->kind == 0x11 && IsJump<5>(u) && Tuple::HasBranchLabel(u) && TargetLabel(u) != t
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
                    if (FgTryCommonTailMerge(func, t)) {
                        next = t;
                        goBack = 1;
                    } else if (FgTryCommonHeadMerge(func, t)) {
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
