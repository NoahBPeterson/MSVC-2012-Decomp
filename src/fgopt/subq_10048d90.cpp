// build: ltcg
// Code motion over the tuple list (fgopt.obj): moves the code behind a jump next to its only way in, replaces a jump to
// a short tail with a copy of that tail, and collects code that ends in a call that does not return at the function's end.

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class Tuple;
class BottomUpInformation {
public:
    bool get_ipIsNoReturn();
};

struct FuncInfo {
    char pad_0[0x50];
    BottomUpInformation bottomUp;  // 0x50
};

#pragma pack(push, 1)
struct tagSYM {
    char pad_0[0x20];
    unsigned char flags;           // 0x20: 0x80 is a function declared not to return
    char pad_21[0x34 - 0x21];
    unsigned char kind;            // 0x34: 4 is a function
    unsigned char labelKind;       // 0x35
    char pad_36;
    Tuple *label;                  // 0x37: of a branch target, its label tuple
    unsigned long bits;            // 0x3b: bit 15, compiled already
    char pad_3f[0x47 - 0x3f];
    unsigned short isUserLabel : 1;// 0x47
    char pad_49[0x58 - 0x49];
    FuncInfo *info;                // 0x58
};
#pragma pack(pop)
struct tagSYMBOL;
enum tagMEMPOOL { POOL_0 };

struct CallCounts {
    char pad_0[0x28];
    __int64 count;                 // 0x28
};

enum {
    KIND_SYMREF = 0x04,
    KIND_CALL = 0x0e,
    KIND_RETURN = 0x0f,
    KIND_BRANCH = 0x11,
    KIND_SWITCH = 0x13,
    KIND_14 = 0x14,
    KIND_END = 0x18,
    KIND_LABEL = 0x1a,
};

class Tuple {
public:
    void *vtable;                  // 0x00
    Tuple *next;                   // 0x04
    int opcode;                    // 0x08
    unsigned char kind;            // 0x0c
    unsigned char isInstr : 1;     // 0x0d
    unsigned char bits_d : 2;
    unsigned char pinned : 1;      // a branch that must stay
    unsigned char field_e;         // 0x0e
    unsigned char field_f;         // 0x0f
    unsigned type;                 // 0x10
    int field_14;                  // 0x14
    Tuple *prev;                   // 0x18
    int field_1c;                  // 0x1c
    int field_20;                  // 0x20
    union {
        tagSYM *sym;               // 0x24 of an operand
        unsigned char segment;     // 0x24 of an instruction: hot, cold or not run
    };
    CallCounts *counts;            // 0x28
    tagSYM *labelSym;              // 0x2c
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34
    int field_38;                  // 0x38
    int field_3c;                  // 0x3c: set on a branch that tests a condition

    static int HasBranchLabel(Tuple *t);
    static int HasFallThrough(Tuple *t);
    static Tuple *FindPrev(Tuple *t, unsigned char kind);
    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static Tuple *FindPrevLabelOrInstr(Tuple *t);
    static Tuple *FindPrevLabelOrInstrBB(Tuple *t);
    static Tuple *MakeLabel(tagSYMBOL *sym);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static void InsertBefore(Tuple *at, Tuple *t);
    static void InsertAfter(Tuple *at, Tuple *t);
    static void InsertListAfter(Tuple *at, Tuple *first, Tuple *last);
    static void MoveRangeBefore(Tuple *at, Tuple *first, Tuple *last);
    static void Remove(Tuple *t, int);
    static void Free(Tuple *t);
};

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                  // 0x1c
    Tuple *last;                   // 0x20
};

struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};

struct tagFUNC {
    char pad_0[8];
    tagFLOWGRAPH *graph;           // 0x08
    char pad_c[0xe4 - 0xc];
    unsigned attr;                 // 0xe4
};

// The thread's state, from its first byte on.
struct ThreadState {
    char pad_0[0xdd08];
    int favorSpeed;                // 0xdd08
    char pad_dd0c[0xdd24 - 0xdd0c];
    tagSYM *funcSym;               // 0xdd24: the function being compiled
    char pad_dd28[0x1073c - 0xdd28];
    int profileMode;               // 0x1073c: 1 instrument, 2 optimize
    char pad_10740[0x107fc - 0x10740];
    unsigned segments;             // 0x107fc: how many code segments are in use
};
__declspec(thread) ThreadState tls_0;

tagSYMBOL *newlabel();
void PogoFgSetSegmentLoc(tagFUNC *f);
Tuple *FgSkipExceptBlock(Tuple *t);
Tuple *FgCanMoveCode(Tuple *jump, Tuple *label, tagFUNC *f);
void FgInvertAndSwapBranches(Tuple *a, Tuple *b);
int FgCantCoalesceLabel(Tuple *label);
void FgCoalesceLabelGroup(Tuple *a, Tuple *b, Tuple *keep);
int FgFixInvertedBranches(Tuple *t);
int FgRemoveJumpToNextInstr(Tuple *t, Tuple **next);
Tuple *FgMakeGoto(Tuple *label, Tuple *before);
int LoCheckCallRetToJmp(Tuple *t, tagFUNC *f, Tuple *call, Tuple **a, Tuple ***b);
int csize(tagFUNC *f, Tuple *t);

// Their bodies tell the link which arguments they read and which registers and memory they leave alone.
__declspec(noinline) int Tuple::HasBranchLabel(Tuple *t)
{
    Tuple *src = t->src;
    int found = 0;
    if (src->kind == KIND_SYMREF && src->sym->kind == 3 && src->sym->label)
        found = 1;
    return found;
}

__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline bool IsExtendedBranch(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

static __forceinline bool IsOtherBranch(unsigned op)
{
    return op != 0x54d && (op <= 0x5bb || IsExtendedBranch(op));
}

static __forceinline bool IsGoto(Tuple *t)
{
    return KindOf(t) == KIND_BRANCH && !t->field_3c && IsOtherBranch(t->opcode);
}

// The same questions about an instruction whose kind is known already.
static __forceinline bool IsGoto(Tuple *t, unsigned char kind)
{
    return kind == KIND_BRANCH && !t->field_3c && IsOtherBranch(t->opcode);
}

static __forceinline bool IsConditional(Tuple *t, unsigned char kind)
{
    return kind == KIND_BRANCH && (t->field_3c || !IsOtherBranch(t->opcode));
}

static __forceinline int IsUserLabel(Tuple *label)
{
    int isUserLabel = label->labelSym->isUserLabel;
    __assume(label != 0);
    return isUserLabel;
}

static __forceinline bool IsConditional(Tuple *t)
{
    return KindOf(t) == KIND_BRANCH && (t->field_3c || !IsOtherBranch(t->opcode));
}

static __forceinline Tuple *TargetOf(Tuple *branch)
{
    return branch->src->sym->label;
}

static __forceinline int ProfileMode()
{
    int *mode = &tls_0.profileMode;
    __assume(mode != 0);
    return *mode;
}

static __forceinline bool IsDeclaredNoReturn(tagSYM *sym)
{
    return (sym->flags & 0x80) != 0;
}

static __forceinline int IsCompiled(tagSYM *sym)
{
    if (sym->kind != 4)
        return 0;
    int compiled = (sym->bits >> 15) & 1;
    return compiled;
}

static __forceinline FuncInfo *InfoOf(tagSYM *sym)
{
    FuncInfo *info = sym->info;
    __assume(sym != 0);
    return info;
}

static __forceinline bool IsNoReturn(tagSYM *&sym)
{
    return IsDeclaredNoReturn(sym) || (IsCompiled(sym) && InfoOf(sym)->bottomUp.get_ipIsNoReturn());
}

static __forceinline int EndsBlock(unsigned char kind)
{
    int mask = (1 << kind) & 0xa0000;
    if (!mask)
        return 0;
    return mask;
}

// Moves the code after a jump behind the jump's target when nothing else reaches it.
static __forceinline void MoveCodeToJumps(tagFUNC *f)
{
    Tuple *end = f->graph->last->last;
    Tuple *next;
    for (Tuple *t = f->graph->first->first->next; t != end; t = next) {
        unsigned op = t->opcode;
        next = t->next;
        if (op == 0x56f || op == 0x56d || op == 0x573) {
            next = FgSkipExceptBlock(t);
            continue;
        }
        if (KindOf(t) != KIND_BRANCH || !Tuple::HasBranchLabel(t) || t->pinned)
            continue;

        Tuple *target;
        Tuple *at;
        if (t->field_3c || !IsOtherBranch(op)) {
            if (!IsGoto(next) || next->pinned || !Tuple::HasBranchLabel(next))
                continue;
            target = TargetOf(next);
            at = FgCanMoveCode(next, target, f);
            if (!at) {
                target = TargetOf(t);
                at = FgCanMoveCode(next, target, f);
                if (!at) {
                    next = next->next;
                    continue;
                }
                FgInvertAndSwapBranches(t, next);
            }
            t = next;
            next = t->next;
        } else {
            target = TargetOf(t);
            at = FgCanMoveCode(t, target, f);
        }
        if (!at)
            continue;

        Tuple::MoveRangeBefore(at->next, t->next, target->prev);
        Tuple::Remove(t, 0);
        Tuple *label = Tuple::FindPrevLabelOrInstr(target);
        if (label && KindOf(label) == KIND_LABEL && !FgCantCoalesceLabel(label)) {
            if (IsUserLabel(label)) {
                FgCoalesceLabelGroup(label, target, label);
                target = label;
            } else {
                FgCoalesceLabelGroup(label, target, target);
            }
        }
        next = target->next;
    }
}

// Finds the last instruction of the code at a label, a return or a jump. False: the code can't be copied.
static __forceinline bool FindTailEnd(Tuple *target, Tuple *&last, int &sawLabel, int &sawSpecialLabel)
{
    for (last = target->next; last; last = last->next) {
        unsigned op = last->opcode;
        if (op == 0x517)
            continue;
        if (last->isInstr && (op == 0 || op >= 0x4f5) && op != 0x577)
            return false;
        switch (last->kind) {
        case KIND_CALL:
            continue;
        case KIND_RETURN:
        case KIND_BRANCH:
            if (sawSpecialLabel)
                return false;
            return true;
        case KIND_SWITCH:
        case KIND_END:
            return false;
        case KIND_LABEL: {
            sawLabel = 1;
            unsigned char labelKind = last->labelSym->labelKind;
            if (labelKind == 0x53 || labelKind == 0x56) {
                sawSpecialLabel = 1;
                return false;
            }
            break;
        }
        }
    }
    if (sawSpecialLabel)
        return false;
    return true;
}

// Whether the profile needs this instruction to stay the only one of its kind.
static __forceinline bool IsProfiled(Tuple *t)
{
    if (ProfileMode() == 1) {
        if ((KindOf(t) == KIND_14 && t->opcode == 0x58f) || KindOf(t) == KIND_CALL || t->opcode == 0x595)
            return true;
    }
    if (ProfileMode() == 2 && KindOf(t) == KIND_CALL && t->counts && t->counts->count)
        return true;
    return false;
}

// Replaces a jump to a short piece of code that ends in a return or a jump with that code. The jump itself is left to remove.
static __forceinline bool CopyTail(tagFUNC *f, Tuple *t, Tuple *&next, int &sawSpecialLabel)
{
    int sawLabel = 0;
    Tuple *target = TargetOf(t);
    Tuple *last;
    if (!FindTailEnd(target, last, sawLabel, sawSpecialLabel) || last == t)
        return false;
    if (IsConditional(last))
        return false;
    if (KindOf(last) == KIND_BRANCH && !Tuple::HasBranchLabel(last) && KindOf(last->src) != KIND_SYMREF)
        return false;
    if (IsGoto(last) && Tuple::HasBranchLabel(last) && TargetOf(last) == target)
        return false;

    Tuple *before = Tuple::FindPrevLabelOrInstrBB(target);
    if (!sawLabel && before && IsGoto(before) && !(Tuple::HasBranchLabel(before) && TargetOf(before) == target)) {
        // Nothing falls into the code: move it instead.
        if (tls_0.segments > 0 && target->segment != t->segment)
            return false;
        target->prev->next = last->next;
        last->next->prev = target->prev;
        last->next = 0;
        Tuple::InsertListAfter(t, target, 0);
        next = last;
        return true;
    }

    int limit = tls_0.favorSpeed ? 20 : 2;
    int profiled = 0;
    int size = 0;
    if (!tls_0.favorSpeed) {
        Tuple *first = target->next;
        if (first && first->opcode == 0x597 && KindOf(last) == KIND_RETURN) {
            Tuple *call;
            if ((before && KindOf(before) == KIND_CALL && LoCheckCallRetToJmp(first, f, before, 0, 0)) ||
                ((call = Tuple::FindPrevLabelOrInstrBB(t)) != 0 && KindOf(call) == KIND_CALL &&
                 LoCheckCallRetToJmp(target->next, f, call, 0, 0)))
                limit = tls_0.favorSpeed ? 20 : 10;
        }
    }
    Tuple *p;
    for (p = target->next; size <= limit; p = p->next) {
        if (IsProfiled(p)) {
            profiled = 1;
            break;
        }
        if (p->isInstr)
            size += csize(f, p);
        if (p == last)
            break;
    }
    if (size > limit || profiled)
        return false;
    if (tls_0.segments > 0 && target->segment != t->segment && size > csize(f, t))
        return false;

    Tuple *after = t;
    for (p = target->next;; p = p->next) {
        if (KindOf(p) != KIND_LABEL) {
            Tuple *copy = Tuple::Copy(p, POOL_0);
            Tuple::InsertAfter(after, copy);
            after = copy;
        }
        if (p == last)
            break;
    }
    if (IsGoto(after))
        next = after;
    return true;
}

static __forceinline void CopyTails(tagFUNC *f, int &sawSpecialLabel)
{
    Tuple *end = f->graph->last->last;
    Tuple *next;
    for (Tuple *t = f->graph->first->first->next; t != end; t = next) {
        next = t->next;
        if (KindOf(t) != KIND_BRANCH || !Tuple::HasBranchLabel(t) || t->pinned)
            continue;
        if (IsConditional(t)) {
            if (FgFixInvertedBranches(t))
                next = t->next;
            continue;
        }
        if (FgRemoveJumpToNextInstr(t, &next))
            continue;
        if (CopyTail(f, t, next, sawSpecialLabel))
            Tuple::Remove(t, 0);
    }
}

// Collects at the end of the function the code that ends in a call that does not return.
static __forceinline void MoveNoReturnCode(tagFUNC *f)
{
    unsigned char wanted = 1;
    if (ProfileMode() != 0 || IsNoReturn(tls_0.funcSym))
        wanted = 0;
    if (f->attr & 0x4a00000) {
        _ReadWriteBarrier();
        wanted = 0;
    }
    if (!wanted)
        return;

    Tuple *end = Tuple::FindPrev(f->graph->last->last, KIND_END);
    while (KindOf(end->prev) == KIND_LABEL)
        end = end->prev;
    Tuple *mark = Tuple::MakeLabel(newlabel());
    Tuple::InsertBefore(end, mark);
    Tuple *stop = mark->prev->next;
    Tuple *jump = 0;
    Tuple *next;
    for (Tuple *t = f->graph->first->first; t != stop; t = next) {
        next = t->next;
        if (KindOf(t) == KIND_CALL && KindOf(t->src) == KIND_SYMREF && t->src->sym && IsNoReturn(t->src->sym) && jump) {
            Tuple *first = jump->next;
            Tuple *label = Tuple::FindNext(t, KIND_LABEL);
            if (!label)
                return;
            Tuple::MoveRangeBefore(end, first, label->prev);
            if (Tuple::HasFallThrough(jump)) {
                Tuple *back = Tuple::MakeLabel(newlabel());
                Tuple::InsertBefore(first, back);
                if (!FgRemoveJumpToNextInstr(FgMakeGoto(back, jump->next), 0) && IsConditional(jump) &&
                    Tuple::HasBranchLabel(jump))
                    FgFixInvertedBranches(jump);
            }
            next = jump->next;
            continue;
        }
        if (EndsBlock(KindOf(t)) || KindOf(t) == KIND_RETURN)
            jump = t;
    }
}

// @ 0x10048d90 open 93% regalloc: whole body, and all blocks pair up with the original's. With its block order forced the registers of f, t, last, target and the kinds still differ, and so do the instructions around their stack slots. Tried: fit with the order forced, single reg, spill and prio lines, three spellings of HasBranchLabel's body. A climb over reg and prio lines without the block order takes away 40% of the difference with prio _limit$1 first, _after$1 last, _p$2 first, _t$1#3 last and reg _target$1 edi, _target$1#2 edx, _end$1 ebx, _op$1#1 ebx, _f$1 edi, and stops there
void FgCodeMotion(tagFUNC *f)
{
    int sawSpecialLabel = 0;
    if (tls_0.segments > 0)
        PogoFgSetSegmentLoc(f);
    if (ProfileMode() == 1)
        return;
    MoveCodeToJumps(f);
    CopyTails(f, sawSpecialLabel);
    MoveNoReturnCode(f);
}
