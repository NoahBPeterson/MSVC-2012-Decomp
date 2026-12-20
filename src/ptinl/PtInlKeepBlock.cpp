// Keeps a block when it is inlined: runs PtInlProcessInstr over its instructions, then moves the given list in after its label.
#include "tuple.h"

struct tagBV {
    unsigned *bits;                                 // 0
    unsigned cBit;                                  // 4
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                                   // 0x1c
    Tuple *end;                                     // 0x20
};
enum WPA_PHASE {};

void __fastcall PtInlProcessInstr(tagFUNC *, Tuple *, tagBV *, tagBV *, int);
void __fastcall WpaBUEnterFunc(tagFUNC *, WPA_PHASE);

// @ 0x1017e7d0 open 94% regalloc: original keeps the Wpa call out of line (profile) and spills the loop end to the bv1 slot with next in ebx; ours inlines the call and spills next
void __fastcall PtInlKeepBlock(tagFUNC *func, tagBLOCK *block, Tuple *moved, tagBV *bv1, tagBV *bv2)
{
    if (bv1 && bv1->bits)
        WpaBUEnterFunc(func, (WPA_PHASE)2);
    Tuple *t = block->first->next;
    Tuple *end = block->end;
    while (t != end) {
        Tuple *next = t->next;
        if (t->flags & TUPLE_IS_INSTR)
            PtInlProcessInstr(func, t, bv1, bv2, (int)end);
        t = next;
    }
    Tuple *where = block->first;
    if (where->kind == KIND_LABEL)
        where = where->next;
    while (moved) {
        Tuple *next = moved->next;
        Tuple::MoveAfter(where, moved);
        moved = next;
    }
}
