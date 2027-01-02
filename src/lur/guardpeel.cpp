// build: ltcg
// Guard and peel a loop (lur.obj): in front of the loop goes a copy of its test, which jumps past the copies when too
// few iterations are left, and then `count` copies of its body.
//
// Some callees stand in this file under their own names because the link used what it knew of them, as in
// unrollfixed.cpp: which arguments they do not read, and which registers they leave alone.
#include "loop.h"
#include "fesymbol.h"
#include "block.h"
#include "accessors.h"
#include "context.h"
#include "tuple.h"

CHECKED_READ(prev)
CHECKED_READ(last)

struct tagSYM;
struct tagBLOCK;
class Tuple;
struct tagFUNC;
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

#pragma pack(push, 1)
#pragma pack(pop)

// One of the branches to a label.
struct BranchListTuple {
    void *vtable;
    BranchListTuple *next;                           // 0x4
    char pad_8[8];
    Tuple *branch;                                   // 0x10
};

enum { KIND_BRANCH = 0x11, KIND_INTRINSIC = 0x12 };  // Tuple::kind
enum { OP_ASSIGN = 0x510, OP_ADD = 0x52c, OP_JUMP = 0x547, INTRIN_PREFETCH = 0x20b };

struct BlockEdge {
    char pad_0[8];
    tagBLOCK *block;                                 // 0x8
};



// The loop unroller's record of the loop, as far as this function reads it.

// A secondary induction variable.

Tuple *__fastcall LurDeriveExitLabel(tagLOOP *loop);
void __fastcall LurRemoveIvStride(tagLOOP *loop);
Tuple *__fastcall LurPeelBody(tagLOOP *loop, Tuple *last, Tuple **copyEnd, Tuple *unused, int unused2);
void __fastcall LurTieDupToOriginal(Tuple *dup, Tuple *orig);
int __fastcall LurMultipleExits(tagLOOP *loop);
int __fastcall LurEarlyExit(tagLOOP *loop, Tuple *t);
void __fastcall LurGenFinalValueCode(tagLOOP *loop, Tuple *branch, Tuple *exitLabel, Tuple *iv, int copies);
void __fastcall LurRenameIvs(tagLOOP *loop, Tuple *copy, int number);
Tuple *__fastcall LurRenameReductions(tagLOOP *loop, Tuple *copy, int unused);
void __fastcall LurModifyInterf(tagLOOP *loop, Tuple *copy, Tuple *baseline);
void __fastcall LurRemoveExtraPrefetches(tagLOOP *loop, Tuple *copy, int number, int unused);
tagSYMBOL *__fastcall newlabel();
Tuple *__fastcall LurInsertTripCountCode(tagLOOP *loop, tagBLOCK *block);
Tuple *__fastcall LurCreatePeelGuard(tagBLOCK *block, Tuple **end);
tagBLOCK *__fastcall LurNewBlock(tagFUNC *func, tagBLOCK *a, tagBLOCK *b);
Tuple *__fastcall LurGenerateNewStrideCode(tagLOOP *loop, int n, Tuple *unused, Tuple *unused2, Tuple *where);
void __fastcall PogoLurGuardAndPeel(tagLOOP *loop, int count, Tuple *label);
void __fastcall PogoFixCBranch(Tuple *branch, unsigned char condition);
void __fastcall LurInitialModuloReductionCode(tagLOOP *loop, tagBLOCK *block);
void __fastcall LurFinalReductionCode(tagLOOP *loop, Tuple *t);

Tuple *__fastcall LurDeriveBottomOfCopy(Tuple *copy);
Tuple *__fastcall LurRenameReductionInstrs(Tuple *a, Tuple *b);
void __fastcall SduRemoveTree(Tuple *t);

// As in search.cpp.
__declspec(noinline) Tuple *Tuple::FindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if (t->flags & TUPLE_IS_INSTR)
            return t;
    return 0;
}

// As in peel_t114.cpp.
__declspec(noinline) Tuple *LurPeelBody(tagLOOP *loop, Tuple *t, Tuple **out, Tuple *, int)
{
    Tuple *first = loop->header->first->next;
    if (first != t) {
        Tuple::Unlink(first);
        Tuple *saved = t->next;
        t->next = 0;
        Tuple *copy = Tuple::CopyUniqueList(loop->header->first, (Tuple **)MEMPOOL_DEFAULT);
        t->next = saved;
        Tuple::InsertAfter(loop->header->first, first);
        *out = LurDeriveBottomOfCopy(copy);
        return copy;
    }
    first->next = 0;
    *out = first;
    return first;
}

// Stand-ins: they leave unread the same parameters as the real functions.
__declspec(noinline) Tuple *LurRenameReductions(tagLOOP *loop, Tuple *copy, int)
{
    Tuple *result = 0;
    for (tagLOOP *l = loop; l; l = l->next)
        result = LurRenameReductionInstrs(copy, l->header->first);
    return result;
}

__declspec(noinline) void LurRemoveExtraPrefetches(tagLOOP *, Tuple *copy, int number, int)
{
    if (!number || !copy)
        return;
    for (Tuple *t = copy; t; ) {
        Tuple *next = t->next;
        if (t->kind == KIND_INTRINSIC && t->intrinNum == INTRIN_PREFETCH)
            SduRemoveTree(t);
        t = next;
    }
}

__declspec(noinline) Tuple *LurGenerateNewStrideCode(tagLOOP *loop, int n, Tuple *, Tuple *, Tuple *where)
{
    Tuple *iv = loop->lur->iv;
    Tuple *sum = Tuple::MakeTmpBinary(OP_ADD, iv->type, Tuple::Copy(iv, MEMPOOL_DEFAULT),
                                      Tuple::MakeIntConst(iv->type, n * loop->lur->stride->value), Tuple::InsertAfter,
                                      where);
    return Tuple::MakeUnary(OP_ASSIGN, iv->type, Tuple::Copy(iv, MEMPOOL_DEFAULT), sum->dst, Tuple::InsertAfter, sum);
}

// What is passed for an argument that the callee does not read is a guess.
// @ 0x101728a0 forced 0,2,3,5,7,8,9,10,11,12,21,22,23,25,26,31,32,33,13,14,15,18,19,20,16,17,24,4,27,29,30,28/1,6; frame align pad; reg t662 ecx; reg t672 eax; reg _symbol$1 ecx
Tuple *__fastcall LurGuardAndPeel(tagFUNC *func, tagLOOP *loop, int count, Tuple **guardBranch, int reductions)
{
    Tuple *exitLabel = LurDeriveExitLabel(loop);
    if (tlsContext.profileMode == 2)
        PogoLurGuardAndPeel(loop, count, 0);
    if (tlsContext.renameIvs && LurMultipleExits(loop))
        Tuple::MakeBranch(OP_JUMP, 0, exitLabel, 0, 0, Tuple::InsertAfter, loop->latch->last);

    // The copy of the loop's test goes before the block that enters the loop.
    tagBLOCK *entry = ((BlockEdge *)loop->preheader->outArcs)->block;
    Tuple *tripCount = LurInsertTripCountCode(loop, entry);
    Tuple *guardEnd;
    Tuple *guard = LurCreatePeelGuard(entry, &guardEnd);
    Tuple *last = guardEnd;
    guard->prev = entry->last->prev;
    entry->last->prev->next = guard;
    loop->preheader->first->prev = last;
    last->next = loop->preheader->first;
    entry->last = guard;

    Tuple *label = Tuple::MakeLabel(newlabel());
    label->branches = 0;
    label->labelSymbol->flags_47 |= 0x10;
    Tuple::InsertAfter(guard, label);

    // The loop's own test now compares the trip count with `count`, and jumps to the label.
    *guardBranch = entry->last->prev;
    Tuple *compare = (*guardBranch)->prev;
    if (tlsContext.profileMode)
        PogoFixCBranch(*guardBranch, 3);
    (*guardBranch)->cc = 3;
    Tuple *old = compare->src;
    Tuple::ReplaceSrc(compare, old, Tuple::Copy(tripCount, MEMPOOL_DEFAULT));
    Tuple::ReplaceSrc(compare, compare->src->next, Tuple::MakeIntConst(tripCount->type, count));
    unsigned bits = tripCount->type.bits;
    Tuple *branch = *guardBranch;                          // read before the store
    compare->type.bits = bits;
    Tuple::RemoveFromBranchList(branch->src->symbol->target_37, branch);
    Tuple *target = (*guardBranch)->src;
    tagSYMBOL *symbol = label->labelSymbol;
    Tuple *moved = *(Tuple *volatile *)guardBranch;        // loaded a second time in the original
    target->symbol = symbol;
    Tuple::AddToBranchList(label, moved);

    Tuple *end = entry->last;
    Tuple *tail = end->prev;
    if (tlsContext.renameIvs)
        LurRemoveIvStride(loop);
    Tuple *originalEnd = Read_prev(Read_prev(Read_prev(Read_last(loop->latch))));

    Tuple *copyEnd;
    for (int i = 0; i < count; ++i) {
        Tuple *copy = LurPeelBody(loop, originalEnd, &copyEnd, originalEnd, i);
        if (tlsContext.renameIvs) {
            LurTieDupToOriginal(Tuple::FindNextInstr(copy), Tuple::FindNextInstr(loop->header->first));
            if (tlsContext.tls_efb0) {
                Tuple *iv = loop->lur->iv;
                if (LurMultipleExits(loop)) {
                    for (Tuple *t = copy; t; t = t->next)
                        if (t->kind == KIND_BRANCH && LurEarlyExit(loop, t))
                            LurGenFinalValueCode(loop, t, exitLabel, iv, i);
                }
            }
        }
        if (tlsContext.renameIvs) {
            LurRenameIvs(loop, copy, i);
            LurModifyInterf(loop, copy, 0);
            LurRemoveExtraPrefetches(loop, copy, i, i);
        }
        if (reductions)
            LurRenameReductions(loop, copy, i);
        tail->next = copy;
        copy->prev = tail;
        end->prev = copyEnd;
        copyEnd->next = end;
        tail = copyEnd;
    }

    if (reductions) {
        // The reductions are added up where the guard leaves the copies: that place must not have another way in.
        Tuple *target = guardEnd->src->symbol->target_37;
        if (guardEnd != ((BranchListTuple *)target->refs)->branch || ((BranchListTuple *)target->refs)->next) {
            tagBLOCK *exitBlock = Tuple::FindBlock(exitLabel);
            tagBLOCK *block = LurNewBlock(func, exitBlock, exitBlock);
            target = Tuple::MakeLabel(newlabel());
            target->branches = 0;
            Tuple::InsertAfter(block->first, target);
            Tuple::ReplaceBranchTarget(guardEnd, target, 0);
        }
        LurFinalReductionCode(loop, target);
        LurInitialModuloReductionCode(loop, entry);
    }
    if (tlsContext.renameIvs)
        tail = LurGenerateNewStrideCode(loop, count, tail, tail, copyEnd);
    return tail;
}
