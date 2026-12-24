// build: ltcg
// The two walks of VNF_RepairDoLoops (vect_vnf.obj): the first brackets the parts of every do-loop with pragmas and
// moves the parts together, the second turns the pragmas into basic blocks again. None of the three has a public name.
#include "tuple.h"

enum { OPCODE_LOOP_PRAGMA = 0x597 };

struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *marker;                                  // 0x1c
    Tuple *end;                                     // 0x20
};

// The record behind a do-loop's field_3c.
struct DoLoopInfo {
    char field_0[0x24];
    Tuple *bodyStart;                               // 0x24
    Tuple *preStart;                                // 0x28
    Tuple *postStart;                               // 0x2c
    char field_30[0x14];
    unsigned char field_44;                         // 0x44
    char field_45[0xf];
    Tuple *bodyEnd;                                 // 0x54
    Tuple *preEnd;                                  // 0x58
    Tuple *postEnd;                                 // 0x5c
    char field_60[0xc];
    Tuple *sibling;                                 // 0x6c
};

static __forceinline DoLoopInfo *Info(Tuple *t) { return (DoLoopInfo *)t->field_3c; }

tagSYMBOL *newlabel();
tagBLOCK *VNF_InsertStmtBlock(tagFUNC *, tagBLOCK *, Tuple *);

// The body of Tuple::FindBlock (tuple/instrblock.cpp): its callers here rely on the registers it leaves alone.
__declspec(noinline) tagBLOCK *Tuple::FindBlock(Tuple *t)
{
    do {
        if (t->kind == KIND_BLOCK)
            return (tagBLOCK *)t->field_28;
        t = t->prev;
    } while (t);
    return 0;
}

// Put a pragma around each of the loop's three parts, then the parts one after the other.
// @ 0x101ebd20 exact
Tuple *__fastcall sub_101ebd20(tagFUNC *, Tuple *t)
{
    Tuple *pragma = Tuple::MakePragma(OPCODE_LOOP_PRAGMA);
    Tuple::InsertAfter(Info(t)->bodyStart, pragma);
    Info(t)->bodyStart = pragma;
    pragma = Tuple::MakePragma(OPCODE_LOOP_PRAGMA);
    Tuple::InsertBefore(Info(t)->bodyEnd, pragma);
    Info(t)->bodyEnd = pragma;
    pragma = Tuple::MakePragma(OPCODE_LOOP_PRAGMA);
    Tuple::InsertAfter(Info(t)->preStart, pragma);
    Info(t)->preStart = pragma;
    pragma = Tuple::MakePragma(OPCODE_LOOP_PRAGMA);
    Tuple::InsertBefore(Info(t)->preEnd, pragma);
    Info(t)->preEnd = pragma;
    pragma = Tuple::MakePragma(OPCODE_LOOP_PRAGMA);
    Tuple::InsertAfter(Info(t)->postStart, pragma);
    Info(t)->postStart = pragma;
    pragma = Tuple::MakePragma(OPCODE_LOOP_PRAGMA);
    Tuple::InsertBefore(Info(t)->postEnd, pragma);
    Info(t)->postEnd = pragma;
    Tuple::InsertListAfter(t, Info(t)->preStart, 0);
    Tuple::InsertListAfter(Info(t)->preEnd, Info(t)->bodyStart, 0);
    Tuple::InsertListAfter(Info(t)->bodyEnd, Info(t)->postStart, 0);
    return Info(t)->sibling;
}

// Replace the pragmas around one part of a loop: a new block tuple ends the part's last block, and what is left of
// the part is taken out of the list.
// @ 0x101ebe10 exact
__declspec(noinline) void __fastcall sub_101ebe10(Tuple *&first, Tuple *&last)
{
    Tuple *start = first;
    Tuple *end = last;
    first = start->prev;
    Tuple *block = Tuple::MakeBlock();
    last = block;
    Tuple::FindBlock(end)->end = block;
    Tuple::InsertBefore(end, last);
    Tuple::RemoveEx(start);
    Tuple::RemoveEx(end);
    Tuple::UnlinkList(first, last);
}

// @ 0x101ebc00 forced reg t189 ecx; reg t188 ecx; reg t187 ecx
Tuple *__fastcall sub_101ebc00(tagFUNC *func, Tuple *t)
{
    Info(t)->field_44 = 1;
    sub_101ebe10(Info(t)->bodyStart, Info(t)->bodyEnd);
    sub_101ebe10(Info(t)->preStart, Info(t)->preEnd);
    sub_101ebe10(Info(t)->postStart, Info(t)->postEnd);
    Tuple *label = Tuple::MakeLabel(newlabel());
    Tuple::InsertAfter(Info(t)->bodyStart, label);
    label = Tuple::MakeLabel(newlabel());
    Tuple *next = t->next;
    tagBLOCK *block = (tagBLOCK *)next->field_28;
    Tuple::InsertAfter(next, label);
    VNF_InsertStmtBlock(func, block, label->next);
    Tuple::FindBlock(t)->end = t->next;
    return Info(t)->sibling;
}
