// build: ltcg
// Code motion over the tuple list (fgopt.obj): moves the code behind a jump next to its only way in, replaces a jump to
// a short tail with a copy of that tail, and collects code that ends in a call that does not return at the function's end.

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
    int field_3f;                  // 0x3f: of a label; FgRemoveJumpToNextInstr asks for it
    char pad_43[4];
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
    KIND_16 = 0x16,
    KIND_END = 0x18,
    KIND_19 = 0x19,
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
    unsigned char kind = src->kind;
    __assume(kind != 0);
    if (kind == KIND_SYMREF && src->sym->kind == 3 && src->sym->label)
        found = 1;
    return found;
}

// The size of an instruction in bytes. This body is invented, with the two functions it calls: the real one is much longer.
// It uses the same registers and may change the same memory, which is all that its caller's code depends on.
int Decode(Tuple *t, char *text);
int MapOpcode(int opcode);
__declspec(noinline) int csize(tagFUNC *, Tuple *t)
{
    char text[0x40];
    int size = Decode(t, text);
    t->opcode = MapOpcode(t->opcode);
    return size;
}

__declspec(noinline) Tuple *Tuple::FindPrevLabelOrInstrBB(Tuple *t)
{
    for (t = t->prev; t; t = t->prev) {
        if (t->isInstr)
            return t;
        if (t->kind == KIND_19)
            break;
        if (t->kind == KIND_LABEL)
            return t;
    }
    return 0;
}

__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// The accessors below read a member into a variable and return that. Their __assume lines say nothing new: they keep the
// inlined read a statement of its own, so that c2 doesn't join it with another read of the same member, or read it later.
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

static __forceinline int FavorsSpeed()
{
    return tls_0.favorSpeed;
}

// The same flag through a reference: the original reads it a second time, and c2 joins two reads that are written alike.
static __forceinline int FavorsSpeedAgain()
{
    int &speed = tls_0.favorSpeed;
    __assume(&speed != 0);
    return speed;
}

static __forceinline unsigned char SegmentOf(Tuple *t)
{
    unsigned char segment = t->segment;
    __assume(t != 0);
    return segment;
}

static __forceinline unsigned Segments()
{
    unsigned segments = tls_0.segments;
    __assume(1);
    return segments;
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
    return sym->info;
}

static __forceinline tagSYM *SymOf(Tuple *t)
{
    tagSYM *&sym = t->sym;
    __assume(&sym != 0);
    return sym;
}
static __forceinline tagSYM *FuncSym()
{
    tagSYM *&sym = tls_0.funcSym;
    __assume(&sym != 0);
    return sym;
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
    Tuple *end1 = f->graph->last->last;
    Tuple *next1;
    for (Tuple *t1 = f->graph->first->first->next; t1 != end1; t1 = next1) {
        unsigned op1 = t1->opcode;
        next1 = t1->next;
        if (op1 == 0x56f || op1 == 0x56d || op1 == 0x573) {
            next1 = FgSkipExceptBlock(t1);
            continue;
        }
        if (KindOf(t1) != KIND_BRANCH || !Tuple::HasBranchLabel(t1) || t1->pinned)
            continue;

        Tuple *target1;
        Tuple *at1;
        if (t1->field_3c || !IsOtherBranch(op1)) {
            if (!IsGoto(next1) || next1->pinned || !Tuple::HasBranchLabel(next1))
                continue;
            target1 = TargetOf(next1);
            at1 = FgCanMoveCode(next1, target1, f);
            if (!at1) {
                target1 = TargetOf(t1);
                at1 = FgCanMoveCode(next1, target1, f);
                if (!at1) {
                    next1 = next1->next;
                    continue;
                }
                FgInvertAndSwapBranches(t1, next1);
            }
            t1 = next1;
            next1 = t1->next;
        } else {
            target1 = TargetOf(t1);
            at1 = FgCanMoveCode(t1, target1, f);
        }
        if (!at1)
            continue;

        Tuple::MoveRangeBefore(at1->next, t1->next, target1->prev);
        Tuple::Remove(t1, 0);
        Tuple *label1 = Tuple::FindPrevLabelOrInstr(target1);
        if (label1 && KindOf(label1) == KIND_LABEL && !FgCantCoalesceLabel(label1)) {
            if (IsUserLabel(label1)) {
                FgCoalesceLabelGroup(label1, target1, label1);
                target1 = label1;
            } else {
                FgCoalesceLabelGroup(label1, target1, target1);
            }
        }
        next1 = target1->next;
    }
}

// Finds the last instruction of the code at a label, a return or a jump. False: the code can't be copied.
static __forceinline bool FindTailEnd(Tuple *target, Tuple *&last, int &sawLabel, int &sawCall, int &sawSpecialLabel)
{
    for (last = target->next; last; last = last->next) {
        unsigned op = last->opcode;
        if (op == 0x517)
            continue;
        if (last->isInstr && (op == 0 || op >= 0x4f5) && op != 0x577)
            return false;
        switch (last->kind) {
        case KIND_CALL:
            sawCall = 1;                // nobody reads it, but the original does test for a call here
            break;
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

void FgRemoveBranch(Tuple *branch);
void PogoTupCondToUncondBranch(Tuple *branch, int);

// Removes a jump to the instruction behind it. The body is here (its marker is in removejumptonext.cpp) because it tells
// the link that the address in out isn't kept: CopyTails may then read other memory before it stores `following`.
__declspec(noinline) int FgRemoveJumpToNextInstr(Tuple *jump, Tuple **out)
{
    int crossedLabel = 0;
    int cleanup = 0;
    if (jump->pinned)
        return 0;

    Tuple *first = jump->next;
    for (Tuple *t = first; t; t = t->next) {
        if (!crossedLabel && (t->opcode == 0x54e || t->opcode == 0x54c))
            cleanup = 1;
        else if (t->isInstr)
            return 0;
        if (t->kind == KIND_16 && t->opcode == 0x59f)
            return 0;
        if (t->kind != KIND_LABEL)
            continue;
        if (t != jump->src->sym->label) {
            if (t->labelSym->field_3f)
                crossedLabel = 1;
            continue;
        }
        if (tls_0.profileMode && !IsGoto(jump))
            PogoTupCondToUncondBranch(jump, 0);
        FgRemoveBranch(jump);
        if (cleanup) {
            for (Tuple *p = first; p != t; ) {
                Tuple *next = p->next;
                if (p->opcode == 0x54e || p->opcode == 0x54c) {
                    if (out && *out == p)
                        *out = (*out)->next;
                    Tuple::Remove(p, 0);
                }
                p = next;
            }
        }
        return 1;
    }
    return 0;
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

// Replaces a jump to a short piece of code that ends in a return or a jump with that code. Removes the jump too when it did.
static __forceinline bool CopyTail(tagFUNC *f, Tuple *t, Tuple *&next, Tuple *&following, int &sawSpecialLabel)
{
    Tuple *target = TargetOf(t);
    int sawLabel = 0;
    int sawCall = 0;
    Tuple *last;
    if (!FindTailEnd(target, last, sawLabel, sawCall, sawSpecialLabel) || last == t)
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
        if (Segments() > 0 && SegmentOf(target) != SegmentOf(t))
            return false;
        target->prev->next = last->next;
        Tuple *prev = target->prev;
        last->next->prev = prev;
        last->next = 0;
        Tuple::InsertListAfter(t, target, 0);
        next = last;
        Tuple::Remove(t, 0);
        return true;
    }

    int profiled = 0;
    int limit = FavorsSpeed() ? 20 : 2;
    int size = 0;
    if (!FavorsSpeedAgain()) {
        Tuple *first = target->next;
        if (first && first->opcode == 0x597 && KindOf(last) == KIND_RETURN) {
            if (before && KindOf(before) == KIND_CALL && LoCheckCallRetToJmp(first, f, before, 0, 0))
                limit = FavorsSpeed() ? 20 : 10;
            else {
                Tuple *call = Tuple::FindPrevLabelOrInstrBB(t);
                if (call && KindOf(call) == KIND_CALL && LoCheckCallRetToJmp(target->next, f, call, 0, 0))
                    limit = FavorsSpeed() ? 20 : 10;
            }
        }
    }
    Tuple *p1;
    for (p1 = target->next; size <= limit; p1 = p1->next) {
        if (IsProfiled(p1)) {
            profiled = 1;
            break;
        }
        if (p1->isInstr)
            size += csize(f, p1);
        if (p1 == last)
            break;
    }
    if (size > limit || profiled)
        return false;
    if (Segments() > 0 && SegmentOf(target) != SegmentOf(t) && size > csize(f, t))
        return false;

    Tuple *after2 = t;
    for (p1 = target->next;; p1 = p1->next) {
        if (KindOf(p1) != KIND_LABEL) {
            Tuple *copy = Tuple::Copy(p1, POOL_0);
            Tuple::InsertAfter(after2, copy);
            after2 = copy;
        }
        if (p1 == last)
            break;
    }
    next = IsGoto(after2) ? after2 : following;
    Tuple::Remove(t, 0);
    return true;
}

static __forceinline void CopyTails(tagFUNC *f, int &sawSpecialLabel)
{
    Tuple *end2 = f->graph->last->last;
    Tuple *next2;
    for (Tuple *t2 = f->graph->first->first->next; t2 != end2; t2 = next2) {
        next2 = t2->next;
        Tuple *following = next2;
        if (KindOf(t2) != KIND_BRANCH || !Tuple::HasBranchLabel(t2) || t2->pinned)
            continue;
        if (IsConditional(t2)) {
            if (FgFixInvertedBranches(t2))
                next2 = t2->next;
            continue;
        }
        if (!FgRemoveJumpToNextInstr(t2, &following) && CopyTail(f, t2, next2, following, sawSpecialLabel)) {
            continue;
        }
        next2 = following;
    }
}

static __forceinline Tuple *SkipLabels(Tuple *t)
{
    while (KindOf(t->prev) == KIND_LABEL)
        t = t->prev;
    return t;
}

// Collects at the end of the function the code that ends in a call that does not return.
static __forceinline void MoveNoReturnCode(tagFUNC *f)
{
    bool wanted = true;
    if (ProfileMode() != 0 || IsDeclaredNoReturn(FuncSym()) ||
        (IsCompiled(FuncSym()) && InfoOf(FuncSym())->bottomUp.get_ipIsNoReturn()))
        wanted = false;
    if ((f->attr & 0x4000000) || (f->attr & 0x800000) || (f->attr & 0x200000))
        wanted = false;
    if (!wanted)
        return;

    Tuple *end3 = SkipLabels(Tuple::FindPrev(f->graph->last->last, KIND_END));
    Tuple *mark = Tuple::MakeLabel(newlabel());
    Tuple::InsertBefore(end3, mark);
    Tuple *stop = mark->prev->next;
    Tuple *jump = 0;
    Tuple *next3;
    for (Tuple *t3 = f->graph->first->first; t3 != stop; t3 = next3) {
        next3 = t3->next;
        if (KindOf(t3) == KIND_CALL && KindOf(t3->src) == KIND_SYMREF && t3->src->sym &&
            (IsDeclaredNoReturn(SymOf(t3->src)) ||
             (IsCompiled(SymOf(t3->src)) && InfoOf(SymOf(t3->src))->bottomUp.get_ipIsNoReturn())) &&
            jump) {
            Tuple *first3 = jump->next;
            Tuple *label3 = Tuple::FindNext(t3, KIND_LABEL);
            if (!label3)
                return;
            Tuple::MoveRangeBefore(end3, first3, label3->prev);
            if (Tuple::HasFallThrough(jump)) {
                Tuple *back = Tuple::MakeLabel(newlabel());
                Tuple::InsertBefore(first3, back);
                if (!FgRemoveJumpToNextInstr(FgMakeGoto(back, jump->next), 0) && IsConditional(jump) &&
                    Tuple::HasBranchLabel(jump))
                    FgFixInvertedBranches(jump);
            }
            next3 = jump->next;
            continue;
        }
        if (((1 << KindOf(t3)) & 0xa0000) || KindOf(t3) == KIND_RETURN)
            jump = t3;
    }
}

// @ 0x10048d90 forced 0,2,3,4,7,22,23,34,35,36,9,10,11,12,13,14,26,27,40,41,42,43,16,18,19,20,28,29,30,47,48,32,33,5,6,49,50,65,66,77,78,85,86,87,100,101,102,103,104,135,136,137,24,25,37,38,39,51,52,53,69,31,44,45,46,56,70,71,72,73,57,58,59,83,97,98,99,132,133,134,84,67,68,79,54,60,74,75,76,93,94,170,171,172,173,174,175,176,178,82,61,62,63,64,91,92,120,55,88,89,90,109,110,111,112,116,121,122,179,140,141,142,143,144,188,189,145,146,196,197,123,124,198,125,126,128,129,130,131,232,236,237,239,240,241,238,243,147,148,149,150,151,152,153,154,247,212,213,214,21,138,177~,248,249,250,256,165,166,15,199,200,201,207,208,95,96,113,114,167,115,17/1,117,118,119,155,156,157,158,159,160,161,162,163,164,8,80,81,105,106,107,108,168,169,139,180,181,182,183,184,185,186,187,190,191,192,193,194,195,202,203,204,205,206,209,210,211,127,215,216,217,218,219,220,221,222,223,224,225,226,227,228,229,230,231,233,234,235,242,244,245,246,251,252,253,254,255,257,258,259,260,261,262,263,264; lines docs/forced/10048d90.txt
void FgCodeMotion(tagFUNC *f)
{
    int sawSpecialLabel = 0;
    if (Segments() > 0)
        PogoFgSetSegmentLoc(f);
    if (ProfileMode() == 1)
        return;
    MoveCodeToJumps(f);
    CopyTails(f, sawSpecialLabel);
    MoveNoReturnCode(f);
}
