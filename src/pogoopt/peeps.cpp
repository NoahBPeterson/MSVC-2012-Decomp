// Peepholes on pairs of branches that use the profile: the more frequent way is made the shorter one.
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(dst)


#pragma pack(push, 1)
struct LABELSYM { char pad_0[0x37]; Tuple *target; };
#pragma pack(pop)
// How often a branch went each way.
struct PROFILECOUNTS {
    char pad_0[0x10];
    int status;
    char pad_14[0x20 - 0x14];
    __int64 taken;
    __int64 notTaken;
};
struct tagBLOCK { tagBLOCK *next; tagBLOCK *prev; char pad_8[0x1c - 8]; Tuple *first; Tuple *last; };
struct tagFLOWGRAPH { tagBLOCK *first; tagBLOCK *last; };
struct tagFUNC { char pad_0[8]; tagFLOWGRAPH *graph; char pad_c[0x48 - 0xc]; int lineBase; };
struct _iobuf;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

Tuple *__fastcall FgMakeGoto(Tuple *, Tuple *);
unsigned long __fastcall LinVirtualToPhysicalLine(unsigned long);
int __cdecl PogoWriteLog(const char *, ...);
extern const unsigned long TupCCExclude[];                // for each condition, the ones that cannot hold with it
extern AccessControlled<_iobuf *, ValidateNoWorkerWrite> PogoLogFile;
extern const char g_1003caa4[], g_1003cad8[], g_1003ca68[];
extern __declspec(thread) unsigned tls_dcb0;              // the current line of the file
extern __declspec(thread) unsigned tls_dcbc;              // the current line of the function

// Whether a branch is an unconditional one.
static __forceinline bool IsGoto(Tuple *t)
{
    return !t->field_3c && t->opcode != 0x54d &&
           ((unsigned)t->opcode <= 0x5bb || (unsigned)t->opcode >= 0x71d || t->opcode == 0x627 || t->opcode == 0x63f ||
            t->opcode == 0x6ae || t->opcode == 0x6af);
}

static __forceinline unsigned char Kind(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind <= 0xff);                               // always true; keeps the load apart from the compare
    return kind;
}
// The second operand; volatile because the original reads it again for each test.
static __forceinline Tuple *Second(Tuple *t) { return *(Tuple *volatile *)&t->next; }

static __forceinline unsigned char ConditionCode(Tuple *t)
{
    unsigned char code = t->condition & 0x1f;
    __assume(code <= 0x1f);                               // always true; keeps the code as a byte of its own
    return code;
}
static __forceinline Tuple *BranchTarget(Tuple *t) { return ((LABELSYM *)t->src->sym)->target; }
static __forceinline PROFILECOUNTS *BranchCounts(Tuple *t) { return (PROFILECOUNTS *)t->field_28; }

static __forceinline void SetCurrentLine(tagFUNC *func, Tuple *t)
{
    tls_dcbc = t->line;
    if (t->line)
        tls_dcb0 = t->line + func->lineBase;
}

// @ 0x102139b0 forced reg _t$1 edx; reg _labels$1 esi
void __fastcall PogoOptBranchPairPeep(tagFUNC *func)
{
    // Number the labels, to see whether a branch goes forward.
    unsigned labels = 0;
    for (Tuple *t = func->graph->first->first; t; t = t->next)
        if (t->kind == 0x1a)
            t->field_3c = ++labels;

    unsigned label = 0;
    for (Tuple *t = func->graph->first->first; t; t = t->next) {
        if (t->kind == 0x1a)
            label = t->field_3c;
        if (t->kind != 0x11 || IsGoto(t) || (t->flags & 8) || t->dst || !Tuple::HasBranchLabel(t))
            continue;
        Tuple *second = Tuple::FindNextLabelOrInstr(t);
        if (!second || second->kind != 0x11 || (second->flags & 8) || second->dst || !Tuple::HasBranchLabel(second))
            continue;
        if (IsGoto(second)) {
            // jcc A; jmp B: the static prediction takes a branch back and not one forward.
            PROFILECOUNTS *counts = BranchCounts(t);
            Tuple *target = BranchTarget(t);
            Tuple *otherTarget = BranchTarget(second);
            int forward = label < (unsigned)target->field_3c;
            int otherForward = label < (unsigned)otherTarget->field_3c;
            __assume(forward <= 1);                 // always true; keeps the flag as a value
            if (!(forward && !otherForward && counts->notTaken > counts->taken ||
                  forward && otherForward && counts->notTaken <= counts->taken ||
                  !forward && !otherForward && counts->notTaken > counts->taken))
                continue;
            Tuple::InvertCBranch(t);
            Tuple::ReplaceBranchTarget(t, otherTarget, 0);
            Tuple::ReplaceBranchTarget(second, target, 0);
            if (PogoLogFile.value) {
                SetCurrentLine(func, t);
                tls_dcb0 = LinVirtualToPhysicalLine(tls_dcb0);
                PogoWriteLog(g_1003cad8, tls_dcb0);
            }
        } else if (TupCCExclude[ConditionCode(t)] & (1 << ConditionCode(second))) {
            // Two branches that are never both taken: the more frequent one goes first.
            PROFILECOUNTS *counts = BranchCounts(t);
            PROFILECOUNTS *secondCounts = BranchCounts(second);
            __int64 taken = counts->taken;
            __int64 secondTaken = secondCounts->taken;
            if (secondTaken <= taken)
                continue;
            secondCounts->notTaken += taken;
            counts->notTaken -= secondTaken;
            Tuple::MoveBefore(t, second);
            if (PogoLogFile.value) {
                SetCurrentLine(func, t);
                tls_dcb0 = LinVirtualToPhysicalLine(tls_dcb0);
                PogoWriteLog(g_1003caa4, tls_dcb0);
            }
        }
    }
}

// A memory reference; the mask goes through a variable to keep the original's `and`.
static __forceinline int IsMemRef(unsigned char kind)
{
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// With `prio _next$1 70; reg _next$1#1 ecx; spill _next$1#2; reg _end$1#2 edx` all but the first read of t->next is the
// original's: here it goes through edx, and branch is read from next's stack slot. With `reg _next$1 ecx` alone that read
// and the registers of end and changed are right, but next also stays in ecx where it is written and read later.
// In a whole-program build with FindNextLabelOrInstr's body beside it, changed goes to esi with no line, and end to edx
// with `prio _next$1 70` alone.
// @ 0x10215080 open 96% regalloc: next lives in ecx until branch is copied from it, and in memory from then on
void __fastcall PogoOptPeeps(tagFUNC *func)
{
    int changed;
    do {
        changed = 0;
        Tuple *end = func->graph->last->last;
        Tuple *next;
        for (Tuple *t = func->graph->first->first->next; t != end; t = next) {
            next = t->next;
            // cmp; jcc; cmp; jcc
            if (t->opcode != 0x32)
                continue;
            Tuple *branch = t->next;
            if (branch->kind != 0x11 || IsGoto(branch))
                continue;
            Tuple *second = Tuple::FindNextLabelOrInstr(branch);
            if (!second || second->opcode != 0x32)
                continue;
            Tuple *secondBranch = second->next;
            if (!secondBranch || secondBranch->kind != 0x11 || IsGoto(secondBranch))
                continue;
            if (!Tuple::HasBranchLabel(branch) || !Tuple::HasBranchLabel(secondBranch))
                continue;
            next = second;
            PROFILECOUNTS *counts = BranchCounts(branch);
            PROFILECOUNTS *secondCounts = BranchCounts(secondBranch);
            if (counts->status == 3 || secondCounts->status == 3)
                continue;
            __int64 taken = counts->taken;
            __int64 secondTaken = secondCounts->taken;
            if (secondCounts->notTaken > taken && Tuple::CmpLeafs(branch->src, secondBranch->src)) {
                // jcc A; cmp; jcc B; A: becomes jcc A; cmp; jncc A; jmp B; A:
                Tuple *label = Tuple::FindNextLabelOrInstr(secondBranch);
                if (label->kind == 0x1a && BranchTarget(branch) == label) {
                    FgMakeGoto(BranchTarget(secondBranch), label);
                    Tuple::InvertCBranch(secondBranch);
                    Tuple::ReplaceBranchTarget(secondBranch, label, 0);
                    secondTaken = secondCounts->taken;
                }
            }
            if (secondTaken == 0 || taken >= secondTaken)
                continue;
            int sameSrc = Tuple::CmpLeafs(t->src, second->src);
            Tuple *src = second->src;
            if (!sameSrc) {
                if (IsMemRef(Kind(Second(src))) ||
                    (Kind(Second(src)) == 2 && (Second(src)->operandFlags & 0x100)))
                    continue;
                if (Tuple::CmpLeafs(branch->src, secondBranch->src)) {
                    if (ConditionCode(branch) != 1 || ConditionCode(secondBranch) != 1)
                        continue;
                    if (Kind(t->src->next) != 7 || Kind(second->src->next) != 7)
                        continue;
                }
            } else {
                if (IsMemRef(src->kind) || (src->kind == 2 && (src->operandFlags & 0x100)))
                    continue;
                if (IsMemRef(Kind(Second(src))) ||
                    (Kind(Second(src)) == 2 && (Second(src)->operandFlags & 0x100)))
                    continue;
                if (Tuple::CmpLeafs(branch->src, secondBranch->src))
                    continue;
            }
            Tuple *after = Tuple::FindNextInstr(secondBranch);
            tagSYM *reg = second->dst->reg;               // a variable: its address goes through ecx, as in the original
            if (Tuple::ListUsesReg(after, reg))
                continue;
            after = Tuple::FindNextInstr(BranchTarget(secondBranch));
            reg = second->dst->reg;
            if (Tuple::ListUsesReg(after, reg))
                continue;
            Tuple::MoveBefore(t, second);
            Tuple::MoveBefore(t, secondBranch);
            secondCounts->notTaken += taken;
            counts->notTaken -= secondTaken;
            next = t;
            changed = 1;
            if (PogoLogFile.value) {
                tls_dcbc = t->next->line;
                if (t->next->line)
                    tls_dcb0 = t->next->line + func->lineBase;
                tls_dcb0 = LinVirtualToPhysicalLine(tls_dcb0);
                PogoWriteLog(g_1003ca68, tls_dcb0, secondTaken, taken);
            }
        }
    } while (changed);
}
