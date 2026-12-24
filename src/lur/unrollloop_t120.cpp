// build: ltcg
// Completely unrolls a loop whose trip count is known: the body is copied once for each iteration after the first.
#include "tuple.h"

#pragma pack(push, 1)
struct LabelInfo { char field_0[0x38]; int field_38; };
struct tagSYMBOL { char field_0[0x37]; LabelInfo *label; };
#pragma pack(pop)
struct tagLOOP;
struct tagBLOCK {
    tagBLOCK *next;                                 // 0x00
    char field_4[0x18];
    Tuple *first;                                   // 0x1c
    Tuple *last;                                    // 0x20
    char field_24[0x88];
    tagLOOP *loop;                                  // 0xac
    char field_b0[0xe];
    short depth;                                    // 0xbe
};
struct LurExit { tagBLOCK *block; LurExit *next; };
struct tagLOOP {
    tagLOOP *next;                                  // 0x00
    tagLOOP *nested;                                // 0x04
    tagLOOP *parent;                                // 0x08
    int field_c[2];
    tagBLOCK *header;                               // 0x14
    tagBLOCK *latch;                                // 0x18
    int field_1c[2];
    LurExit *exits;                                 // 0x24
};
struct DupTuple { char field_0[0x26]; unsigned char flags_26; char field_27[5]; Tuple *original; };

Tuple *LurDeriveExitLabel(tagLOOP *loop);
void LurRemoveIvStride(tagLOOP *loop);
void LurRenameIvs(tagLOOP *loop, Tuple *first, int copy);
void LurModifyInterf(tagLOOP *loop, Tuple *copy, Tuple *previous);
void LurRemoveExtraPrefetches(tagLOOP *loop, Tuple *copy, int count, int);
Tuple *LurDeriveBottomOfCopy(Tuple *copy);
void LurCalculateFinalValues(tagLOOP *loop, unsigned char condition, Tuple *where);
void PogoLurUnrollFixed(tagLOOP *loop, int count, Tuple *branch);

// The thread's state.
struct ThreadState {
    char pad_0[0xefa8];
    int renameIvs;                                  // 0xefa8
    char pad_efac[0x1073c - 0xefac];
    int pogoPhase;                                  // 0x1073c
};
__declspec(thread) ThreadState tls_0;

// These two are in lur.obj too (small.cpp): the calls below count on the registers that they leave alone.
__declspec(noinline) int LurMultipleExits(tagLOOP *loop)
{
    int count = 0;
    for (LurExit *e = loop->exits; e; e = e->next) {
        count++;
        if (count > 1)
            return 1;
    }
    return 0;
}

__declspec(noinline) void LurTieDupToOriginal(Tuple *dup, Tuple *orig)
{
    while (dup) {
        if (dup->flags & TUPLE_IS_INSTR) {
            ((DupTuple *)dup)->flags_26 |= 1;
            ((DupTuple *)dup)->original = orig;
        }
        orig = orig->next;
        dup = dup->next;
    }
}

// @ 0x10172e90 open 96% regalloc: 10 bytes differ with speed off, shrinkwrap off, prio _compare$1 last, the dead arguments of PogoLurUnrollFixed (2), Tuple::Remove (1) and LurRemoveExtraPrefetches (0,3), and layout 0,1,2,3,4,5,6,8,...,20,23,...,33,38,39,34,35,36,37,21,22/7: copy is loaded into edx for LurRemoveExtraPrefetches and through eax for LurDeriveBottomOfCopy, ours the other way round; no set of reg _copy$1#1..#5 lines, copyprop off or spelling of last tried gives it. Nor do the real bodies of the three callees in this file, or any single one of 319 reg and prio lines
void LurCompletelyUnrollLoop(tagLOOP *loop, __int64 count)
{
    Tuple *branch = loop->latch->last->prev;
    Tuple *compare = branch->prev;
    unsigned char condition = branch->condition & 0x1f;
    if (LurMultipleExits(loop))
        return;
    LurDeriveExitLabel(loop);
    if (tls_0.renameIvs && count > 1)
        LurRemoveIvStride(loop);
    Tuple *bottom = compare->prev;
    if (tls_0.pogoPhase == 2) {
        PogoLurUnrollFixed(loop, (int)count, branch);
        ((tagSYMBOL *)branch->src->sym)->label->field_38 = 0;
    } else {
        Tuple::RemoveBranch(branch);
        Tuple::Remove(compare, 0);
    }

    // The first copy keeps the original's place.
    Tuple *tail = bottom;
    Tuple *after = bottom->next;
    bottom->next = 0;
    Tuple *original = Tuple::CopyUniqueList(loop->header->first, 0);
    LurTieDupToOriginal(original, loop->header->first);
    LurRenameIvs(loop, original, 0);
    bottom->next = after;
    for (int i = 0; i < count - 1; i++) {
        Tuple *next = bottom->next;
        bottom->next = 0;
        Tuple *copy = Tuple::CopyUniqueList(loop->header->first, 0);
        LurTieDupToOriginal(copy, loop->header->first);
        if (tls_0.renameIvs && count > 1) {
            LurRenameIvs(loop, copy, i + 1);
            LurModifyInterf(loop, copy, original);
        }
        LurRemoveExtraPrefetches(loop, copy, -1, 0);
        Tuple *last = LurDeriveBottomOfCopy(copy);
        bottom->next = next;
        tail->next = copy;
        copy->prev = tail;
        after->prev = last;
        last->next = after;
        tail = last;
    }
    if (tls_0.renameIvs && count > 1)
        LurCalculateFinalValues(loop, condition, tail->next);
    Tuple *next = bottom->next;
    bottom->next = 0;
    LurRenameIvs(loop, loop->header->first, 0);
    bottom->next = next;

    // The blocks belong to the parent loop now.
    tagLOOP *parent = loop->parent;
    if (parent) {
        for (tagBLOCK *block = loop->header; block != loop->latch->next; block = block->next) {
            block->depth--;
            block->loop = parent;
        }
        tagLOOP *p = parent->nested;
        if (p == loop) {
            parent->nested = loop->next;
        } else {
            for (; p; p = p->next) {
                if (p->next == loop) {
                    p->next = loop->next;
                    break;
                }
            }
        }
    }
}
