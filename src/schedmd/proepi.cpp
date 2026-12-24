// build: ltcg /O1 /Ob1
// Restore the scheduled function's prologue and epilogue.
#include "tuple.h"
#include "accessors.h"

// Reads through these accessors are not merged with one another, as in the original.
CHECKED_READ(next)
CHECKED_READ(proAnchor)
CHECKED_READ(epiAnchor)
CHECKED_READ(count)
struct FuncNode {
    char pad_0[0x1c];
    Tuple *first;
    Tuple *last;
};
struct FuncLists { FuncNode *head, *tail; };
struct tagFUNC {
    char pad_0[8];
    FuncLists *lists;
    char pad_c[0x50];
    unsigned char flags;
};

struct Scheduler {
    char pad_0[0x1073c];
    int skip;
    char pad_10740[0x11c54 - 0x10740];
    Tuple *proAnchor, *epiAnchor;
    Tuple *saved[20];
    int count;
};
__declspec(thread) Scheduler tls_0;
extern unsigned short g_100420a8[];
__declspec(noreturn) void assert(const unsigned short *, int);

// The three list operations stand in this file because the scan relies on the
// registers they leave alone.
__declspec(noinline) void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}
__declspec(noinline) void Tuple::InsertAfter(Tuple *where, Tuple *t)
{
    t->next = where->next;
    where->next = t;
    t->prev = where;
    t->next->prev = t;
}
__declspec(noinline) void Tuple::InsertBefore(Tuple *where, Tuple *t)
{
    t->prev = where->prev;
    where->prev = t;
    t->next = where;
    t->prev->next = t;
}

static __forceinline Scheduler *State()
{
    Scheduler *state = &tls_0;
    __assume(state != 0);
    return state;
}

// The n-th displaced tuple.
static __forceinline Tuple *Saved(int n)
{
    Scheduler *state = State();
    return state->saved[n];
}

// @ 0x10196210 open 94% regalloc: with these lines one place is left: the original clears i in front of the test of the count and compares the count with it, here the test has the constant and i is cleared behind it: speed off; spill k1429#2; counts entry=10000000 fill L3#1=20000/9980000 L3#2=9960040/19960 L6#1=9960040/20352949 @27=6189628 @28=3770412 @25=3770412 @26=7192913 L11#1=3762872/7540 L11#2=3770/3770 L29#1=9927676/32364 L32#1=66121/32994416 L32#2=9861555/23132861 L36#1=9927676/20759523 L37#1=20759523/0 L15#1=3770/0 L19#1=1885/1885 L26#1=1885/1885 L38#1=0/0; slot func -4; slot anchor -8
void SchmdRestoreProEpi(tagFUNC *func)
{
    int steps = 0;
    if (tls_0.skip == 1 || (func->flags & 1))
        return;
    Tuple *pro = func->lists->head->first->next;
    while (pro->opcode != 0x595)
        pro = pro->next;
    // The distance test restarts from the head after locating the prologue.
    for (Tuple *p = Read_next(func->lists->head->first); p != Read_proAnchor(State()); p = p->next)
        ++steps;
    if (steps < 30 || Read_count(State()) <= 0) {
        Tuple::Unlink(pro);
        Tuple::InsertAfter(Read_proAnchor(State()), pro);
    } else {
        if (Read_proAnchor(State()) != Saved(0))
            assert(g_100420a8, 0x1e7);
        Tuple *anchor = pro->prev;
        int i = 0;
        if (Read_count(State()) > i) {
            Tuple **saved = State()->saved;
            do {
                Tuple::Unlink(*saved);
                Tuple::InsertAfter(anchor, *saved);
                ++i;
                ++saved;
            } while (i < Read_count(State()));
        }
    }
    if (!Read_epiAnchor(State()))
        return;
    Tuple *epi = func->lists->tail->last->prev;
    while (epi && epi->opcode != 0x597)
        epi = epi->prev;
    Tuple::Unlink(epi);
    Tuple *p = func->lists->head->first->next;
    while (p->opcode != 0x595) {
        if (p == Read_epiAnchor(State())) {
            while (p->opcode != 0x595)
                p = p->next;
            Tuple::InsertAfter(p, epi);
            return;
        }
        p = p->next;
    }
    Tuple::InsertBefore(Read_epiAnchor(State()), epi);
}
