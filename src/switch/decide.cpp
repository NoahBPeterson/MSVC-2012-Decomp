// build: ltcg
// Deciding how to lower a switch: jump table versus linear search.
#include "tuple.h"
#include "pool.h"
#include "context.h"


struct casenode_st {
    casenode_st *next;
    casenode_st *prev;
    int f8, fc, f10, f14;
    Tuple *t;
    int rest[11];
};

struct tagSYM;

// The thread's state from where this file's link puts it (docs/codegen.md, "Thread-local state"): the list mode
// is at 0x1073c.
// volatile: the original reads the mode again at each use, although the search writes nothing.
#define LIST_MODE (*(volatile int *)&tlsContext.profileMode)

unsigned long __fastcall SwMdJumpTableSize(long, unsigned long, unsigned int);
unsigned long __fastcall SwMdLinearSearchSize(casenode_st *, int);

// In this file so that the link knows the search leaves ecx and edx alone (fg/canremove.cpp).
__declspec(noinline) Tuple *Tuple::FindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if (t->flags & 1)
            return t;
    return 0;
}

// A branch with a condition: a cc-setter list or one of the compare opcodes (as in bp/).
#define OPC(t) ((t)->opcode_u32)
#define SW_IS_CONDBR(t) ((t)->level != 0 || OPC(t) == 0x54d || \
        (OPC(t) > 0x5bb && OPC(t) < 0x71d && OPC(t) != 0x627 && OPC(t) != 0x63f && OPC(t) != 0x6ae && OPC(t) != 0x6af))

// @ 0x101e6490 forced recalc k0 on; shrinkwrap off
int __fastcall SwNoDefPossibleCollapseCount(casenode_st *node, Tuple *t)
{
    Tuple *x = Tuple::FindNextInstr(t);
    if (LIST_MODE == 1)
        x = x->next;
    x = Tuple::FindNextInstr(x);
    if (!x)
        return 0;
    if (x->opcode_u32 == 0x54e)
        x = Tuple::FindNextInstr(x);
    if (!x || x->kind != 0x11 || SW_IS_CONDBR(x))
        return 0;
    int value = x->src->locations;
    for (casenode_st *n = node; n; n = n->next) {
        Tuple *y = Tuple::FindNextInstr(n->t);
        if (!y)
            continue;
        if (LIST_MODE == 1)
            y = y->next;
        while (y && y->opcode_u32 == 0x58d && y->next)
            y = Tuple::FindNextInstr(y);
        if (!y)
            continue;
        if (y->opcode_u32 == 0x54e)
            y = Tuple::FindNextInstr(y);
        if (!y || y->kind != 0x11 || SW_IS_CONDBR(y))
            continue;
        if (y->src->locations == value)
            return 1;
    }
    return 0;
}
