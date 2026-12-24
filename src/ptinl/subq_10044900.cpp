// Duplicating an inlinee block: the duplicate is wrapped in inline markers and
// spliced in front of the original (ptinl.obj).
#include "tuple.h"

struct tagARC {
    tagARC *nextOut;                // 0x00
    tagARC *nextIn;                 // 0x04
    struct tagBLOCK *source;        // 0x08
    struct tagBLOCK *destination;   // 0x0c
};
struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    tagBLOCK *prev;                 // 0x04
    void *preds;                    // 0x08
    tagARC *succs;                  // 0x0c
    char field_10[8];
    unsigned flags;                 // 0x18
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
    char field_24[0x9c];
    int field_c0;                   // 0xc0
};
struct tagFUNC {
    void *symbol;                   // 0x00
    void *field_4;                  // 0x04
    void *graph;                    // 0x08
};

// What the compiler keeps per thread, from the variable's start (thread offset 8).
struct ThreadState {
    char field_0[0xdd28];
    int inlining;                   // 0xdd30 in the thread's block
};
extern __declspec(thread) ThreadState tls_8;

// The thread's state as a pointer known not to be null: that keeps `add eax, 8` before the field
// (docs/codegen.md, Thread-local state).
static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    return state;
}

tagBLOCK *__fastcall FgInsertBlock(tagFUNC *func, tagBLOCK *block, Tuple *start, Tuple *end);
void __fastcall PtInlDeleteBlockStartEnd(tagBLOCK *block);
tagARC *__fastcall FgAddArc(tagFUNC *func, tagBLOCK *from, tagBLOCK *to);

// @ 0x10044900 forced 0,39,1,2,8,9,15,13,14,4,5,6,7,3,19,20,21,22,24,25,26,30,31,32,33,29,27,37,38,34,35,36,28,23,10,12/18,16,17,11; counts entry=1000 fill L15#1=1000/1 L17#1=10/1; speed off; frame align pad; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg _start$1 esi; reg t416 esi; reg _prevP$1 eax
void __fastcall PtInlDupInlineeBlock(tagFUNC *f, tagBLOCK *blk)
{
    Tuple *nb;
    Tuple *last;
    Tuple *start;
    Tuple *copy = 0;
    tagBLOCK *dup;

    nb = Tuple::MakeBlock();
    Tuple::InsertAfter(blk->first->prev, nb);
    dup = FgInsertBlock(f, blk, nb, blk->first);

    last = blk->last->prev;
    last->next = 0;
    start = blk->first->next;
    if (start->kind == 0x1a)
        start = start->next;
    if (start != 0) {
        Tuple *m1;
        Tuple *m2;
        Tuple *p;
        Tuple *prevP;
        Tuple *tail;
        Tuple *ins;
        Tuple *x;

        copy = Tuple::CopyUniqueList(start, 0);
        m1 = Tuple::MakePragma(0x5a7);
        prevP = 0;
        for (p = copy; p != 0 && p->kind == 0x16; p = p->next)
            prevP = p;
        if (prevP == 0) {
            m1->next = copy;
            copy->prev = m1;
            copy = m1;
        } else {
            Tuple::InsertListAfter(prevP, m1, 0);
        }
        m2 = Tuple::MakePragma(0x5a8);
        tail = Tuple::GetListTail(copy);
        ins = 0;
        for (x = tail; x != 0 && (x->kind == 0x11 || x->kind == 0x16); x = x->prev) {
            ins = x;
            if (x == m1)
                break;
        }
        if (ins == m1) {
            Tuple::InsertListAfter(ins, m2, 0);
        } else if (ins != 0) {
            Tuple::InsertBefore(ins, m2);
        } else {
            Tuple::InsertListAfter(tail, m2, 0);
        }
        Tuple::InsertListAfter(dup->first, copy, 0);
    }
    blk->last->prev->next = blk->last;
    dup->flags |= 2;
    blk->flags &= ~2;
    if (State()->inlining == 0) {
        PtInlDeleteBlockStartEnd(blk);
        Tuple *end = blk->last;
        Tuple *next;
        for (Tuple *t = blk->first->next; t != end; t = next) {
            next = t->next;
            if (t->opcode == 0x57a) {
                Tuple::Remove(t, 1);
            } else if (t->opcode == 0x57b) {
                do {
                    next = t->next;
                    Tuple::Remove(t, 1);
                    t = next;
                } while (t && t->opcode != 0x57c);
                next = t->next;
                Tuple::Remove(t, 1);
            }
        }
    } else {
        PtInlDeleteBlockStartEnd(dup);
    }
    for (tagARC *arc = blk->succs; arc != 0; arc = arc->nextOut)
        FgAddArc(f, dup, arc->destination);
}

