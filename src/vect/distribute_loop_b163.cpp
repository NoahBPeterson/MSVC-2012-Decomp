// build: ltcg
// Splits a loop in two before a statement: a second DO loop takes the statements ahead of it.
#include "statements_b163.h"

void Vectorize_ShallowCopyDoLoop(Tuple *from, Tuple *to);
tagBLOCK *VNF_InsertStmtBlock(tagFUNC *func, tagBLOCK *after, Tuple *first);

// Its body stands in tuple/instrblock.cpp. It is here because the caller keeps values in edx over the call.
__declspec(noinline) tagBLOCK *Tuple::FindBlock(Tuple *t)
{
    do {
        if (t->kind == KIND_BLOCK)
            return (tagBLOCK *)t->field_28;
        t = t->prev;
    } while (t);
    return 0;
}

// The same for these two (tuple/list_edits.cpp, tuple/insert_ranges.cpp).
__declspec(noinline) void Tuple::UnlinkList(Tuple *first, Tuple *last)
{
    if (first->prev)
        first->prev->next = last->next;
    if (last->next)
        last->next->prev = first->prev;
    first->prev = 0;
    last->next = 0;
}

__declspec(noinline) void Tuple::InsertListAfter(Tuple *where, Tuple *list, Tuple *tail)
{
    Tuple *after = where->next;
    where->next = list;
    list->prev = where;
    if (!after)
        return;
    if (!tail) {
        tail = list;
        while (Tuple *next = tail->next)
            tail = next;
    }
    tail->next = after;
    after->prev = tail;
}

// A stand-in for the callers that know the tail: with it the link keeps the argument.
void InsertRangeAfter(Tuple *where, Tuple *list, Tuple *tail)
{
    Tuple::InsertListAfter(where, list, tail);
}

__declspec(noinline) Tuple *Tuple::FindNextOpcode(Tuple *t, unsigned long opcode)
{
    while ((t = t->next) != 0) {
        if (t->opcode == opcode)
            return t;
    }
    return 0;
}

Tuple *FindOpcodeAfter(Tuple *t, unsigned long opcode) { return Tuple::FindNextOpcode(t, opcode); }

static __forceinline void Link(tagBLOCK *a, tagBLOCK *b)
{
    a->next = b;
    b->prev = a;
}

// Puts the loop's blocks in the order entry, body, exit, between two others.
static __forceinline void LinkLoop(Tuple *loop, tagBLOCK *before, tagBLOCK *after)
{
    tagBLOCK *entry = BlockOf(LoopOf(loop)->entry);
    tagBLOCK *entryEnd = Tuple::FindBlock(PrevOf(LoopOf(loop)->entryEnd));
    tagBLOCK *body = BlockOf(LoopOf(loop)->body);
    tagBLOCK *bodyEnd = Tuple::FindBlock(PrevOf(LoopOf(loop)->bodyEnd));
    tagBLOCK *exit = BlockOf(LoopOf(loop)->exit);
    tagBLOCK *exitEnd = Tuple::FindBlock(PrevOf(LoopOf(loop)->exitEnd));
    Link(before, entry);
    Link(entryEnd, body);
    Link(bodyEnd, exit);
    Link(exitEnd, after);
}

// @ 0x101a9de0 forced 0,1,2,3,4,10,5,7,8,9,6; conv ?MakeDoLoop@Tuple@@SIPAV1@KP6IXPAV1@0@Z0@Z dead=0,1; counts entry=1000 bi@225.0=0:0:0 fill; speed off
Tuple *__fastcall sub_101a9de0(tagFUNC *func, Tuple *loop, tagBLOCK *stmt)
{
    Tuple *copy = Tuple::MakeDoLoop(0x556, Tuple::InsertAfter, loop);
    Vectorize_ShallowCopyDoLoop(loop, copy);
    Tuple::AppendDst(copy, Tuple::Copy(loop->dst, POOL_0));
    LoopOf(copy)->field_45 = LoopOf(loop)->field_45;
    LoopOf(copy)->field_48 = LoopOf(loop)->field_48;
    LoopOf(copy)->field_4c = LoopOf(loop)->field_4c;
    LoopOf(copy)->field_4d = LoopOf(loop)->field_4d;
    LoopOf(copy)->field_4e = LoopOf(loop)->field_4e;
    LoopOf(copy)->field_4f = LoopOf(loop)->field_4f;
    LoopOf(copy)->field_50 = LoopOf(loop)->field_50;
    tagBLOCK *before = Tuple::FindBlock(loop);
    tagBLOCK *between = VNF_InsertStmtBlock(func, before, copy);
    tagBLOCK *after = BlockOf(copy->next);

    Tuple *end = Tuple::MakeBlock();
    Tuple::InsertBefore(stmt->first, end);
    Tuple *first = stmt->first;
    Tuple *last = LoopOf(loop)->bodyEnd;
    LoopOf(loop)->bodyEnd = end;
    Tuple::UnlinkList(first, last);
    Tuple::FindBlock(PrevOf(LoopOf(loop)->bodyEnd))->last = end;
    LoopOf(copy)->body = first;
    LoopOf(copy)->bodyEnd = last;

    tagBLOCK *entry = VNF_InsertStmtBlock(func, between, copy);
    entry->loop_tuple = 0;
    Tuple *entryMark = copy->prev;
    tagBLOCK *exit = VNF_InsertStmtBlock(func, between, copy);
    exit->loop_tuple = 0;
    Tuple *exitMark = copy->prev;
    Tuple::Unlink(entryMark);
    LoopOf(copy)->entry = entryMark;
    Tuple *mark = Tuple::MakeBlock();
    Tuple::InsertListAfter(LoopOf(copy)->entry, mark, 0);
    LoopOf(copy)->entryEnd = mark;
    entry->first = LoopOf(copy)->entry;
    entry->last = LoopOf(copy)->entryEnd;
    Tuple::Unlink(exitMark);
    LoopOf(copy)->exit = exitMark;
    mark = Tuple::MakeBlock();
    Tuple::InsertListAfter(LoopOf(copy)->exit, mark, 0);
    LoopOf(copy)->exitEnd = mark;
    exit->first = LoopOf(copy)->exit;
    exit->last = LoopOf(copy)->exitEnd;

    LinkLoop(loop, before, between);
    LinkLoop(copy, between, after);
    between->last = copy->next;
    tagBLOCK *stop = BlockOf(LoopOf(copy)->exit);
    for (tagBLOCK *b = BlockOf(LoopOf(copy)->body); b != stop; b = NextStatementChecked(b))
        b->loop_tuple = copy;
    LoopOf(copy)->sibling = LoopOf(loop)->sibling;
    LoopOf(loop)->sibling = copy;
    LoopOf(copy)->outer = LoopOf(loop)->outer;
    // Not a slip here: the original starts from the first instruction every time and would never get past a nested loop.
    for (;;) {
        Tuple *inner = Tuple::FindNextOpcode(LoopOf(copy)->body, 0x556);
        if (!inner)
            break;
        LoopOf(inner)->outer = copy;
    }
    LoopOf(copy)->level = LoopOf(loop)->level;
    LoopOf(loop)->field_b0 = true;
    LoopOf(copy)->field_b0 = true;
    return copy;
}
