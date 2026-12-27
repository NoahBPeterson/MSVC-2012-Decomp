// Branch prediction helpers over the instruction list.
#include "context.h"

struct tagBLOCK;

class TupleType {
public:
    unsigned bits;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags, field_e;
    unsigned char condition : 5;
    unsigned char : 3;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    unsigned short line, field_22;
    int field_24, field_28, field_2c;
    Tuple *src;
    Tuple *dst;
    static Tuple *FindUse(Tuple *, Tuple **);
};

// @ 0x10222d90 exact
// noinline keeps the calls in BpPointerHeuristicHelper out of line, as in the original.
__declspec(noinline) int BpIsIntConst(Tuple *t)
{
    return !!((1u << t->kind) & 0x180);
}

// @ 0x10222d70 exact
__declspec(noinline) unsigned char BpGetCondCode(Tuple *t)
{
    Tuple *u;
    Tuple *v = Tuple::FindUse(t, &u);
    if (!v)
        return 0;
    return v->condition;
}

// @ 0x10223090 exact
__declspec(noinline) int IsLeafPointer(Tuple *t)
{
    return ((((unsigned short &)tlsContext.pointerType) ^ (unsigned short)t->type.bits) & 0xfff) == 0;
}

extern unsigned char BpGetCondCode(Tuple *);
extern int IsLeafPointer(Tuple *);
extern int BpIsIntConst(Tuple *);

// @ 0x10223010 exact
int BpPointerHeuristicHelper(Tuple *t)
{
    unsigned char c = BpGetCondCode(t);
    if (c != 1 && c != 2)
        return -1;
    Tuple *s = t->src;
    if (IsLeafPointer(s) && IsLeafPointer(s->next))
        return BpGetCondCode(t) != 1;
    if (IsLeafPointer(s) && BpIsIntConst(s->next))
        return BpGetCondCode(t) != 1;
    if (IsLeafPointer(s->next) && BpIsIntConst(s))
        return BpGetCondCode(t) != 1;
    return -1;
}
